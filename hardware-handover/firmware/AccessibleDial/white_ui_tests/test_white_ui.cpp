
#include "white_ui_core.h"

#include <assert.h>
#include <initializer_list>
#include <stdio.h>

using namespace WhiteUI;

Snapshot confirmed(int value,int step=1) {

    Snapshot s;

    s.state=State::Confirmed;

    s.actual=value;
    s.desired=value;
    s.step=step;

    snprintf(s.boot,sizeof(s.boot),"12345678");
    snprintf(s.sensor,sizeof(s.sensor),"ready");

    return s;
}

int main() {

    // 101 brightness values x 3 profiles x 13 pages.
    unsigned combinations=0;

    for (int v=0;v<=100;++v) {

        for (int step : {1,10,25}) {

            Model m;

            m.update(confirmed(v,step),100);

            assert(m.confirmed());

            for (unsigned p=0;
                 p<unsigned(Page::Count);
                 ++p) {

                m.action(
                    {Action::Select,uint8_t(p)},101
                );

                Frame f=makeFrame(m);

                assert(f.heading[0]);
                assert(f.footer[0]);
                assert(f.count<=24);
                assert(m.current.actual==v);

                ++combinations;
            }
        }
    }

    printf("PASS: %u UI combinations\n",combinations);

    // All states take precedence correctly.
    {
        Model m;

        Snapshot s=confirmed(50);

        m.update(s,100);

        m.action({Action::Next,0},101);

        s.state=State::Pending;
        s.desired=60;

        m.update(s,200);

        assert(m.visiblePage()==Page::Light);
        assert(!strcmp(makeFrame(m).footer,"PENDING"));

        s.state=State::Unavailable;

        m.update(s,300);

        assert(!strcmp(makeFrame(m).value,"--"));

        s.state=State::Simulation;

        m.update(s,400);

        assert(!strcmp(makeFrame(m).footer,"SIMULATION"));

        assert(m.stats.changes==0);
    }

    puts("PASS: pending, unavailable, simulation");

    // Invalid confirmation.
    {
        Model m;
        Snapshot s=confirmed(60);

        s.desired=70;

        m.update(s,100);

        assert(!m.confirmed());
        assert(m.current.state==State::Unavailable);

        s=confirmed(101);

        m.update(s,200);

        assert(!m.confirmed());
    }

    puts("PASS: invalid states rejected");

    // Snapshot expiry.
    {
        Model m;

        m.update(confirmed(50),100);

        m.tick(1301);

        assert(!m.confirmed());
        assert(m.visiblePage()==Page::Light);
    }

    puts("PASS: stale snapshot");

    // History, invalid ranges, duplicates and order.
    {
        History h;

        for (unsigned i=0;i<100;++i) {

            assert(h.observe(int(i),i));

            assert(!h.observe(int(i),i));
        }

        assert(h.count==24);
        assert(h.at(0)==76);
        assert(h.at(23)==99);

        assert(!h.observe(-1,100));
        assert(!h.observe(4096,100));
        assert(!h.observe(50,90));

        h.clear();

        assert(h.observe(100,UINT32_MAX));
        assert(h.observe(200,0));
    }

    puts("PASS: ambient ring and sequence rollover");

    // Session statistics and observed settle time.
    {
        Model m;

        m.update(confirmed(40),100);

        Snapshot s=confirmed(50);

        s.state=State::Pending;
        s.actual=40;

        m.update(s,200);

        m.update(confirmed(50),400);

        assert(m.stats.changes==1);
        assert(m.stats.average()==50);
        assert(m.stats.lastSettle==200);

        s=confirmed(80);

        s.state=State::Simulation;

        m.update(s,500);

        assert(m.stats.changes==1);
    }

    puts("PASS: observed analytics");

    // Preferences checksum and every single-bit error.
    {
        Settings s;

        s.theme=2;
        s.favorites[0]=75;

        uint8_t bytes[Settings::Size];

        s.encode(bytes);

        Settings restored;

        assert(restored.decode(bytes,sizeof(bytes)));
        assert(restored.theme==2);
        assert(restored.favorites[0]==75);

        for (unsigned i=0;i<sizeof(bytes);++i) {

            for (unsigned bit=0;bit<8;++bit) {

                bytes[i]^=uint8_t(1u<<bit);

                assert(!restored.decode(
                    bytes,sizeof(bytes)
                ));

                bytes[i]^=uint8_t(1u<<bit);
            }
        }

        assert(!restored.decode(bytes,1));
    }

    puts("PASS: settings and 80 corruption cases");

    // Capture is read-only, confirmed values only.
    {
        Model m;

        m.update(confirmed(75),100);

        m.action({Action::Capture,1},101);

        assert(m.settings.favorites[1]==75);
        assert(m.current.actual==75);

        Snapshot s=confirmed(20);

        s.state=State::Simulation;

        m.update(s,200);

        m.action({Action::Capture,1},201);

        assert(m.settings.favorites[1]==75);
    }

    puts("PASS: confirmed preset capture");

    // Timer wrap.
    {
        assert(elapsed(10u,UINT32_MAX-9u)==20u);

        Model m;

        m.tick(UINT32_MAX-10u);

        uint64_t before=m.uptime;

        m.tick(10u);

        assert(m.uptime-before==21u);
    }

    puts("PASS: uptime rollover");

    // Automatic home, blank and wake.
    {
        Model m;

        m.settings.idle=true;

        m.update(confirmed(60),100);

        m.action({Action::Next,0},100);

        for (uint32_t t=200;t<=61000;t+=100) {

            m.update(confirmed(60),t);

            m.tick(t);
        }

        assert(m.page==Page::Light);
        assert(m.blank(61000));

        m.action({Action::Wake,0},61001);

        assert(!m.blank(61001));
        assert(m.current.actual==60);
    }

    puts("PASS: auto-home and wake");

    // Repeat page navigation without control changes.
    {
        Model m;

        m.update(confirmed(55),100);

        for (unsigned i=0;i<10000;++i) {

            m.action({Action::Next,0},100+i);

            assert(m.current.actual==55);

            assert(
                unsigned(m.page)<unsigned(Page::Count)
            );
        }
    }

    puts("PASS: 10000 navigation operations");

    puts("PASS: WHITE EDITION CORE TESTS");

    return 0;
}
