
#include <cassert>
#include <cstdio>
#include <cstring>
#include "white_ui_view.h"
#include "matrix_context.h"

static WhiteUI::Snapshot sample(uint32_t now) {

    WhiteUI::Snapshot s;

    s.state = WhiteUI::State::Confirmed;
    s.actual = 75;
    s.desired = 75;
    s.step = 1;

    s.timestamped = true;
    s.producedAt = now;

    s.ambientValid = true;
    s.classified = true;
    s.raw = 2048;
    s.sampleId = 1;

    s.recommendationEnabled = true;
    s.recommendation = 10;

    snprintf(s.sensor, sizeof(s.sensor), "OK");
    snprintf(s.boot, sizeof(s.boot), "12345678");

    return s;
}

int main() {

    {
        WhiteUI::Model m;
        auto s = sample(100);

        m.update(s, 100);

        assert(m.current.ambientValid);
        assert(m.history.count == 1);

        s.raw = 4095;
        s.producedAt = 200;

        m.update(s, 200);

        assert(!m.current.ambientValid);
        assert(m.current.recommendation == 0);
        assert(m.history.at(0) == 2048);
    }

    puts("PASS: conflicting duplicate ADC rejected");

    {
        WhiteUI::Model m;
        auto s = sample(100);

        s.sampleId = 10;

        m.update(s, 100);

        s.sampleId = 9;
        s.producedAt = 200;

        m.update(s, 200);

        assert(!m.current.ambientValid);
        assert(m.history.count == 1);
    }

    puts("PASS: old sample rejected");

    {
        WhiteUI::Model m;
        auto s = sample(100);

        m.update(s, 100);

        for (uint32_t t = 200; t <= 2600; t += 100) {

            s.producedAt = t;
            m.update(s, t);

            assert(m.current.ambientValid);
        }

        s.producedAt = 2601;

        m.update(s, 2601);

        assert(!m.current.ambientValid);
        assert(m.current.recommendation == 0);

        s.sampleId++;
        s.producedAt = 2602;

        m.update(s, 2602);

        assert(m.current.ambientValid);
    }

    puts("PASS: duplicate samples cannot renew TTL");

    {
        WhiteUI::Model m;
        auto s = sample(UINT32_MAX - 100u);

        m.update(s, UINT32_MAX - 100u);

        s.producedAt = 50;

        m.update(s, 50);

        assert(m.current.ambientValid);

        s.producedAt = 2400;

        m.update(s, 2400);

        assert(!m.current.ambientValid);
    }

    puts("PASS: ambient age rollover");

    {
        WhiteUI::Model m;
        auto s = sample(100);

        s.recommendationEnabled = false;
        s.recommendation = 25;

        m.update(s, 100);

        m.action(
            {WhiteUI::Action::Select,
             uint8_t(WhiteUI::Page::Suggestion)},
            101
        );

        auto v = WhiteUI::makeView(m);

        assert(m.current.recommendation == 0);
        assert(strcmp(v.frame.value, "--") == 0);
        assert(strcmp(v.frame.subtitle,
                      "MODE DISABLED") == 0);
        assert(v.tone == WhiteUI::Tone::Gray);
    }

    puts("PASS: disabled recommendation isolated");

    {
        WhiteUI::Model m;
        auto s = sample(100);

        m.update(s, 100);
        m.tick(1301);

        assert(m.current.state ==
               WhiteUI::State::Unavailable);

        s.producedAt = 1302;

        m.update(s, 1302);

        assert(strcmp(m.notice,
                      "CONNECTION RESTORED") == 0);
    }

    puts("PASS: recovery after snapshot expiry");

    {
        MatrixContext::Context x;

        MatrixContext::recordRequest(x, 75, 85, 100);

        MatrixContext::recordConfirmed(x, 90, 200);

        assert(x.pending);
        assert(x.value == 75);

        MatrixContext::recordConfirmed(x, 85, 201);

        assert(!x.pending);
        assert(x.value == 85);
    }

    puts("PASS: incorrect confirmation value rejected");

    {
        MatrixContext::Context x;

        MatrixContext::recordRequest(x, 75, 85, 0);

        MatrixContext::tick(x, 2999);

        assert(x.pending);

        MatrixContext::tick(x, 3000);

        assert(!x.pending);
        assert(x.timedOut);

        assert(
            MatrixContext::choose(x, 3000).mode ==
            MatrixExt::Mode::Notice
        );

        MatrixContext::recordConfirmed(x, 85, 3001);

        assert(x.value == 75);
    }

    puts("PASS: timeout and delayed response isolation");

    {
        MatrixContext::Context x;

        MatrixContext::recordRequest(x, 75, 85, 100);

        x.online = false;

        MatrixContext::tick(x, 101);

        assert(!x.pending);
        assert(!x.directionValid);
        assert(!x.confirmed);

        x.online = true;

        MatrixContext::markRecovered(x, 200);

        assert(
            MatrixContext::choose(x, 1399).mode ==
            MatrixExt::Mode::Status
        );

        MatrixContext::tick(x, 1400);

        assert(!x.recovered);

        assert(
            MatrixContext::choose(x, 1400).mode ==
            MatrixExt::Mode::Bar
        );
    }

    puts("PASS: connection loss and recovery lifecycle");

    {
        MatrixContext::Context x;

        MatrixContext::recordRequest(x, 75, 85, 0);

        MatrixContext::recordConfirmed(x, 85, 120);

        MatrixContext::tick(x, 1650);

        assert(!x.directionValid);
        assert(!x.confirmed);
        assert(!x.pending);

        assert(
            MatrixContext::choose(x, 1650).mode ==
            MatrixExt::Mode::Bar
        );
    }

    puts("PASS: expired transient events cleared");

    puts("HARDENING REGRESSION TESTS PASSED");

    return 0;
}
