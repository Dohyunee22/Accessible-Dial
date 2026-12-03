
#include "white_ui_view.h"

#include <assert.h>
#include <stdio.h>
#include <initializer_list>

using namespace WhiteUI;

Snapshot confirmed(int n,int step=1) {

    Snapshot s;

    s.state=State::Confirmed;
    s.actual=n;
    s.desired=n;
    s.step=step;

    snprintf(s.sensor,sizeof(s.sensor),"OK");

    snprintf(s.boot,sizeof(s.boot),"12345678");

    return s;
}

int main() {

    unsigned combinations=0;

    // 101 values x 3 profiles x 3 themes x 13 pages.
    for (int value=0;value<=100;++value) {

        for (int step : {1,10,25}) {

            for (unsigned theme=0;theme<3;++theme) {

                Model m;

                m.settings.theme=uint8_t(theme);

                m.update(
                    confirmed(value,step),100
                );

                for (unsigned page=0;
                     page<unsigned(Page::Count);
                     ++page) {

                    m.action(
                        {Action::Select,uint8_t(page)},101
                    );

                    View v=makeView(m);

                    assert(v.frame.heading[0]);

                    assert(
                        v.frame.value[0] ||
                        v.frame.graph
                    );

                    assert(v.frame.footer[0]);

                    assert(v.frame.count<=24);

                    assert(m.current.actual==value);

                    if (v.ring) {
                        assert(percentOK(v.gauge));
                    }

                    ++combinations;
                }
            }
        }
    }

    assert(combinations==11817);

    printf(
        "PASS: %u semantic UI combinations\n",
        combinations
    );

    // Confirmation and ring color have distinct roles.
    {
        Model m;

        m.update(confirmed(75),100);

        View v=makeView(m);

        assert(v.glyph==Glyph::Check);

        assert(v.tone==Tone::Green);

        assert(v.ringTone==Tone::Blue);

        assert(!strcmp(v.frame.value,"75%"));
    }

    puts("PASS: confirmed state");

    // Upper and lower boundaries.
    for (int value : {0,100}) {

        Model m;

        m.update(confirmed(value),100);

        View v=makeView(m);

        assert(v.ring);

        assert(v.gauge==value);

        assert(v.ringTone==Tone::Gold);
    }

    puts("PASS: brightness endpoints");

    // Pending values remain distinguishable.
    {
        Model m;

        Snapshot s=confirmed(50);

        s.state=State::Pending;
        s.desired=75;

        m.update(s,100);

        View v=makeView(m);

        assert(v.glyph==Glyph::Clock);

        assert(!strcmp(v.frame.value,"50%"));

        assert(!strcmp(
            v.frame.detail,"REQUEST 75%"
        ));
    }

    puts("PASS: pending state");

    // Unavailable state overrides selected pages.
    {
        Model m;

        m.update(Snapshot(),100);

        for (unsigned page=0;
             page<unsigned(Page::Count);
             ++page) {

            m.action(
                {Action::Select,uint8_t(page)},101
            );

            View v=makeView(m);

            assert(v.glyph==Glyph::Warning);

            assert(v.tone==Tone::Red);

            assert(!v.ring);

            assert(!strcmp(
                v.frame.value,"NOT READY"
            ));
        }
    }

    puts("PASS: unavailable state priority");

    // Simulation never becomes physical confirmation.
    for (int value : {0,50,100}) {

        Model m;

        Snapshot s=confirmed(value);

        s.state=State::Simulation;

        m.update(s,100);

        View v=makeView(m);

        assert(v.glyph!=Glyph::Check);

        assert(!strcmp(
            v.frame.footer,"SIMULATION"
        ));

        assert(!strcmp(
            v.frame.subtitle,"SIMULATED VALUE"
        ));

        m.action({
            Action::Select,
            uint8_t(Page::Network)
        },101);

        v=makeView(m);

        assert(!strcmp(v.frame.value,"SIM"));
    }

    puts("PASS: simulation distinction");

    // Ambient icon validity.
    {
        Model m;

        Snapshot s=confirmed(50);

        s.ambientValid=true;
        s.classified=true;
        s.dark=true;

        s.raw=2380;
        s.sampleId=1;

        m.update(s,100);

        m.action({
            Action::Select,
            uint8_t(Page::Environment)
        },101);

        View v=makeView(m);

        assert(v.glyph==Glyph::Moon);

        assert(!strcmp(v.frame.value,"DARK"));

        s.dark=false;
        s.raw=600;
        s.sampleId=2;

        m.update(s,200);

        v=makeView(m);

        assert(v.glyph==Glyph::Sun);

        assert(!strcmp(v.frame.value,"BRIGHT"));

        s.classified=false;

        m.update(s,300);

        v=makeView(m);

        assert(!strcmp(
            v.frame.detail,"UNCALIBRATED"
        ));

        s.ambientValid=false;

        m.update(s,400);

        v=makeView(m);

        assert(!strcmp(v.frame.value,"--"));
    }

    puts("PASS: ambient presentation");

    // Audio status is not fabricated.
    {
        Model m;

        m.update(confirmed(50),100);

        m.action({
            Action::Select,
            uint8_t(Page::Accessibility)
        },101);

        View v=makeView(m);

        assert(v.glyph==Glyph::Wave);

        assert(!strcmp(v.frame.value,"GUIDE"));
    }

    puts("PASS: audio guide semantics");

    // Stale snapshots cannot remain confirmed.
    {
        Model m;

        m.update(confirmed(50),100);

        m.tick(1301);

        View v=makeView(m);

        assert(v.glyph==Glyph::Warning);
    }

    puts("PASS: stale state priority");

    // Storage failure must remain visible.
    {
        Model m;

        m.update(confirmed(50),100);

        m.message("SAVE FAILED",101);

        View v=makeView(m);

        assert(v.footerTone==Tone::Red);
    }

    puts("PASS: storage failure notice");

    puts("PASS: BAUHAUS UI TESTS");

    return 0;
}
