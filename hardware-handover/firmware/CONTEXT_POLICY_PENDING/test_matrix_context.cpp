#include <cassert>
#include <iostream>
#include "matrix_context.h"

using namespace MatrixContext;

int main() {

    Context x;

    assert(choose(x, 0).mode == Mode::Bar);

    recordRequest(x, 75, 85, 0);

    assert(choose(x, 0).mode == Mode::Right);

    recordConfirmed(x, 85, 120);

    assert(choose(x, 449).mode == Mode::Right);
    assert(choose(x, 450).mode == Mode::Number);
    assert(choose(x, 1649).mode == Mode::Number);
    assert(choose(x, 1650).mode == Mode::Bar);

    std::cout << "PASS: Direction and confirmation timeline\n";

    x = Context{};

    recordRequest(x, 75, 65, 0);
    assert(choose(x, 0).mode == Mode::Left);

    x.online = false;
    assert(choose(x, 1).mode == Mode::Notice);

    x.base = Mode::Off;
    assert(choose(x, 1).mode == Mode::Off);

    x.busOK = false;
    assert(choose(x, 1).hold);

    std::cout << "PASS: Fault, Off and bus priorities\n";

    x = Context{};

    x.environment = true;
    assert(choose(x, 0).mode == Mode::Ambient);

    x.environment = false;
    assert(choose(x, 59999).mode == Mode::Bar);
    assert(choose(x, 60000).mode == Mode::Standby);

    x.activityAt = 60001;
    assert(choose(x, 60001).mode == Mode::Bar);

    std::cout << "PASS: Environment, standby and wake\n";

    x = Context{};
    x.value = 0;

    assert(choose(x, 0).mode == Mode::Off);

    x.automatic = false;
    assert(choose(x, 0).mode == Mode::Bar);

    std::cout << "PASS: Automatic and manual zero policy\n";

    // uint32_t clock rollover
    x = Context{};
    x.activityAt = UINT32_MAX - 100;
    recordRequest(x, 75, 85, UINT32_MAX - 100);
    recordConfirmed(x, 85, 19);

    assert(choose(x, 348).mode == Mode::Right);
    assert(choose(x, 349).mode == Mode::Number);
    assert(choose(x, 1549).mode == Mode::Bar);

    std::cout << "PASS: Clock rollover\n";

    std::size_t cases = 0;

    for (int v = 0; v <= 100; ++v) {
        for (int m = 0;
             m < static_cast<int>(Mode::Count);
             ++m) {

            for (unsigned mask = 0;
                 mask < 32;
                 ++mask) {

                Context c;

                c.value = v;
                c.base = static_cast<Mode>(m);
                c.automatic = (mask & 1) != 0;
                c.online = (mask & 2) != 0;
                c.synchronized = (mask & 4) != 0;
                c.sensorOK = (mask & 8) != 0;
                c.busOK = (mask & 16) != 0;

                const Decision d = choose(c, 0);

                assert(d.mode < Mode::Count);

                if (!c.busOK)
                    assert(d.hold);
                else if (c.base == Mode::Off)
                    assert(d.mode == Mode::Off);
                else if (!c.automatic)
                    assert(d.mode == c.base);
                else if (v == 0)
                    assert(d.mode == Mode::Off);
                else if (!c.online ||
                         !c.synchronized ||
                         !c.sensorOK)
                    assert(d.mode == Mode::Notice);

                ++cases;
            }
        }
    }

    assert(cases == 48480);

    std::cout
        << "PASS: " << cases
        << " policy combinations\n";

    std::cout
        << "CONTEXT POLICY HOST TEST COMPLETE\n";

    return 0;
}
