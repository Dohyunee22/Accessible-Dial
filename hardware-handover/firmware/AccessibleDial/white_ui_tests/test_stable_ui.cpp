
#include "white_ui_view.h"
#include "report_hardware.h"

#include <cassert>
#include <cstdio>
#include <cstring>
#include <initializer_list>

using namespace WhiteUI;
using ReportHardware::SensorHealth;

static Snapshot sample(
    int value,
    const char* sensor = "OK"
) {
    Snapshot s;

    s.state = State::Confirmed;
    s.actual = value;
    s.desired = value;
    s.step = 1;

    snprintf(s.sensor, sizeof(s.sensor), "%s", sensor);
    snprintf(s.boot, sizeof(s.boot), "12345678");

    return s;
}

static void selectPage(
    Model& m, Page p, uint32_t now
) {
    m.action({Action::Select, uint8_t(p)}, now);
}

static bool same(const char* a, const char* b) {
    return strcmp(a,b) == 0;
}

static void checkText(const Frame& f) {

    assert(strlen(f.heading) <= 20);
    assert(strlen(f.value) <= 29);
    assert(strlen(f.subtitle) <= 29);
    assert(strlen(f.detail) <= 27);
    assert(strlen(f.footer) <= 20);

    assert(f.count <= 24);
}

int main() {

    // =====================================================
    // Original four reproduced defects
    // =====================================================

    {
        Model m;

        const char* healthy =
            ReportHardware::healthName(
                SensorHealth::Healthy
            );

        assert(same(healthy, "OK"));

        m.update(sample(75, healthy), 100);
        selectPage(m, Page::Sensor, 101);

        const View v = makeView(m);

        assert(v.tone == Tone::Green);
        assert(v.glyph == Glyph::Check);
        assert(same(v.frame.value, "READY"));
    }

    puts("PASS: actual healthy sensor token");

    {
        Model m;

        m.update(sample(75, "I2C_ERROR"), 100);

        const View v = makeView(m);

        assert(v.glyph == Glyph::Warning);
        assert(v.tone == Tone::Red);
        assert(same(v.frame.value, "75%"));
        assert(same(v.frame.footer, "CHECK SENSOR"));
    }

    puts("PASS: sensor fault does not masquerade as confirmation");

    for (int endpoint : {0,100}) {

        Model m;

        m.update(sample(50), 100);
        m.update(sample(endpoint), 200);

        const int next = endpoint == 100 ? 99 : 1;

        m.update(sample(next), 300);

        const View v = makeView(m);

        assert(!same(v.frame.footer, "MAXIMUM"));
        assert(!same(v.frame.footer, "MINIMUM"));
        assert(same(v.frame.footer, "CONFIRMED"));
    }

    puts("PASS: upper and lower limit notices cleared");

    // =====================================================
    // Actual sensor-health definitions
    // =====================================================

    struct SensorCase {
        SensorHealth health;
        Tone expected;
    };

    const SensorCase sensorCases[] = {
        {SensorHealth::Waiting, Tone::Gold},
        {SensorHealth::ReadFailed, Tone::Red},
        {SensorHealth::MagnetMissing, Tone::Red},
        {SensorHealth::MagnetWeak, Tone::Gold},
        {SensorHealth::MagnetStrong, Tone::Gold},
        {SensorHealth::MagnetInvalid, Tone::Red},
        {SensorHealth::Healthy, Tone::Green},
        {SensorHealth::Stale, Tone::Red}
    };

    unsigned sensorCount = 0;

    for (const SensorCase& c : sensorCases) {

        const char* status =
            ReportHardware::healthName(c.health);

        Model m;

        m.update(sample(50, status), 100);

        selectPage(m, Page::Sensor, 101);

        View v = makeView(m);

        assert(v.tone == c.expected);

        if (c.health != SensorHealth::Healthy) {
            assert(v.glyph != Glyph::Check);
        }

        ++sensorCount;
    }

    assert(sensorCount == 8);

    puts("PASS: eight actual sensor-health definitions");

    // =====================================================
    // Delayed snapshots and clock rollover
    // =====================================================

    {
        Model m;

        Snapshot s = sample(75);

        s.timestamped = true;
        s.producedAt = 100;

        m.update(s, 1300);

        assert(m.current.state == State::Confirmed);

        m.tick(1301);

        assert(m.current.state == State::Unavailable);

        m.update(s, 1400);

        assert(m.current.state == State::Unavailable);
    }

    puts("PASS: producer timestamp and delayed queue rejection");

    {
        Model m;

        Snapshot s = sample(75);

        s.timestamped = true;
        s.producedAt = UINT32_MAX - 100u;

        m.update(s, 50);

        assert(m.current.state == State::Confirmed);

        m.tick(1200);

        assert(m.current.state == State::Unavailable);
    }

    puts("PASS: producer timestamp rollover");

    // =====================================================
    // Ambient expiration
    // =====================================================

    {
        Model m;

        Snapshot s = sample(75);

        s.timestamped = true;
        s.producedAt = 100;

        s.ambientValid = true;
        s.classified = true;

        s.raw = 2380;
        s.dark = true;

        s.sampleId = 1;

        s.recommendation = 10;

        s.ambientAgeAtProduction = 2400;

        m.update(s, 150);

        assert(m.current.ambientValid);

        m.tick(201);

        assert(!m.current.ambientValid);
        assert(m.current.recommendation == 0);
    }

    puts("PASS: ambient sample expiration after queue delay");

    {
        Model m;

        Snapshot s = sample(50);

        s.recommendationEnabled = false;

        m.update(s, 100);
        selectPage(m, Page::Suggestion, 101);

        const View v = makeView(m);

        assert(same(v.frame.subtitle, "MODE DISABLED"));
    }

    puts("PASS: disabled recommendation indication");

    // =====================================================
    // Notice priorities
    // =====================================================

    {
        Model m;

        m.update(sample(75), 100);
        m.message("SAVE FAILED", 110);

        m.update(sample(100), 200);

        const View v = makeView(m);

        assert(same(v.frame.footer, "SAVE FAILED"));
        assert(v.footerTone == Tone::Red);

        m.message("SETTINGS SAVED", 300);

        assert(same(m.notice, "SETTINGS SAVED"));
    }

    puts("PASS: storage failure notice priority");

    {
        Model m;

        m.update(sample(100), 100);
        m.message("MAXIMUM", 110);

        Snapshot s = sample(99);
        s.state = State::Pending;

        m.update(s, 200);

        assert(!same(m.notice, "MAXIMUM"));
    }

    puts("PASS: endpoint notice invalidated by pending state");

    {
        Model m;

        m.update(sample(75), 100);
        m.message("SAVE FAILED", 110);

        m.update(sample(75, "I2C_ERROR"), 120);

        View v = makeView(m);

        assert(v.glyph == Glyph::Warning);
        assert(same(v.frame.footer, "CHECK SENSOR"));

        m.update(sample(75), 130);

        v = makeView(m);

        assert(same(v.frame.footer, "SAVE FAILED"));
    }

    puts("PASS: sensor fault and storage fault priority");

    // =====================================================
    // Exhaustive combinations of presentation states
    // =====================================================

    const char* statuses[] = {
        "OK",
        "WAITING",
        "I2C_ERROR",
        "NO_MAGNET",
        "MAGNET_WEAK",
        "MAGNET_STRONG",
        "MAGNET_INVALID",
        "STALE",
        "UNKNOWN",
        ""
    };

    unsigned combinations = 0;

    for (const char* sensor : statuses) {

        for (int value=0; value<=100; ++value) {

            for (unsigned theme=0; theme<3; ++theme) {

                for (State state : {
                    State::Confirmed,
                    State::Pending,
                    State::Unavailable,
                    State::Simulation
                }) {

                    Model m;

                    m.settings.theme = uint8_t(theme);

                    Snapshot s = sample(value, sensor);

                    s.state = state;

                    if (state == State::Pending) {
                        s.desired = (value+1)%101;
                    }

                    m.update(s, 100);

                    for (unsigned p=0;
                         p<unsigned(Page::Count);
                         ++p) {

                        selectPage(m, Page(p), 101);

                        const View v = makeView(m);

                        checkText(v.frame);

                        if (state == State::Unavailable) {
                            assert(v.glyph == Glyph::Warning);
                            assert(!v.ring);
                            assert(v.tone == Tone::Red);
                        }

                        if (state == State::Simulation) {
                            assert(v.glyph != Glyph::Check);
                            assert(same(
                                v.frame.footer,
                                "SIMULATION"
                            ));
                        }

                        if (state == State::Pending) {
                            assert(v.glyph != Glyph::Check);
                        }

                        if (state == State::Confirmed &&
                            !sensorHealthy(sensor)) {

                            if (m.visiblePage() == Page::Light ||
                                m.visiblePage() == Page::Sensor) {

                                assert(v.glyph != Glyph::Check);
                            }
                        }

                        if (v.ring) {
                            assert(percentOK(v.gauge));
                        }

                        ++combinations;
                    }
                }
            }
        }
    }

    assert(combinations == 157560u);

    printf(
        "PASS: %u stable presentation combinations\n",
        combinations
    );

    puts("PASS: known text-width budgets");
    puts("PASS: all four reproduced UI defects corrected");
    puts("PASS: STABLE UI HOST TESTS");

    return 0;
}
