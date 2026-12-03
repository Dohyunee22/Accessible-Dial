#pragma once

#include <cstdint>
#include "matrix_extended.h"

namespace MatrixContext {

using Mode = MatrixExt::Mode;

constexpr uint32_t DirectionMs = 450;
constexpr uint32_t ConfirmMs = 1200;
constexpr uint32_t StandbyMs = 60000;

// Provisional display-policy timeout.
// The transport adapter must enforce its own contract.
constexpr uint32_t PendingMaxMs = 3000;
constexpr uint32_t RecoveryMs = 1200;

enum class Reason : uint8_t {
    BusUnavailable,
    UserOff,
    ManualSelection,
    ZeroBrightness,
    SimulationIsolated,
    SystemFault,
    Recovered,
    Direction,
    Confirmed,
    Inactivity,
    Environment,
    Normal
};

struct Context {
    Mode base = Mode::Bar;

    int value = 75;

    bool automatic = true;
    bool busOK = true;
    bool online = true;
    bool synchronized = true;
    bool sensorOK = true;

    bool simulation = false;
    bool recovered = false;
    bool pending = false;
    bool timedOut = false;
    int requestedValue = -1;
    uint32_t recoveredAt = 0;
    bool environment = false;

    bool directionValid = false;
    Mode direction = Mode::Right;
    uint32_t directionAt = 0;

    bool confirmed = false;
    uint32_t confirmedAt = 0;
    uint32_t confirmationDelay = 0;

    uint32_t activityAt = 0;
};

struct Decision {
    Mode mode;
    Reason reason;
    bool hold;
};

inline uint32_t elapsed(
    uint32_t now,
    uint32_t then
) {
    return static_cast<uint32_t>(now - then);
}

inline Decision choose(
    const Context& x,
    uint32_t now
) {
    if (!x.busOK)
        return {
            Mode::Off,
            Reason::BusUnavailable,
            true
        };

    if (x.base == Mode::Off ||
        x.base >= Mode::Count ||
        x.value < 0 ||
        x.value > 100)
        return {
            Mode::Off,
            Reason::UserOff,
            false
        };

    if (!x.automatic)
        return {
            x.base,
            Reason::ManualSelection,
            false
        };

    if (x.value == 0)
        return {
            Mode::Off,
            Reason::ZeroBrightness,
            false
        };

    if (x.simulation)
        return {
            x.base,
            Reason::SimulationIsolated,
            false
        };

    if (!x.online ||
        !x.synchronized ||
        !x.sensorOK)
        return {
            Mode::Notice,
            Reason::SystemFault,
            false
        };

    if (x.timedOut ||
        (x.pending &&
         elapsed(now, x.directionAt) >= PendingMaxMs))
        return {
            Mode::Notice,
            Reason::SystemFault,
            false
        };

    if (x.recovered &&
        elapsed(now, x.recoveredAt) < RecoveryMs)
        return {
            Mode::Status,
            Reason::Recovered,
            false
        };

    if (x.directionValid &&
        (x.direction == Mode::Left ||
         x.direction == Mode::Right) &&
        (x.pending ||
         elapsed(now, x.directionAt) < DirectionMs))
        return {
            x.direction,
            Reason::Direction,
            false
        };

    const uint32_t confirmAge =
        elapsed(now, x.confirmedAt);

    if (!x.pending &&
        x.confirmed &&
        confirmAge >= x.confirmationDelay &&
        confirmAge - x.confirmationDelay < ConfirmMs)
        return {
            Mode::Number,
            Reason::Confirmed,
            false
        };

    if (!x.pending &&
        elapsed(now, x.activityAt) >= StandbyMs)
        return {
            Mode::Standby,
            Reason::Inactivity,
            false
        };

    if (x.environment)
        return {
            Mode::Ambient,
            Reason::Environment,
            false
        };

    return {
        x.base,
        Reason::Normal,
        false
    };
}

inline void clearTransient(Context& x) {
    x.directionValid = false;
    x.confirmed = false;
    x.pending = false;
    x.timedOut = false;
    x.requestedValue = -1;
    x.confirmationDelay = 0;
}

inline void markRecovered(Context& x, uint32_t now) {
    clearTransient(x);
    x.recovered = true;
    x.recoveredAt = now;
    x.activityAt = now;
}

inline void tick(Context& x, uint32_t now) {

    if (!x.online || !x.synchronized ||
        !x.sensorOK || x.simulation) {

        clearTransient(x);
        x.recovered = false;
        return;
    }

    if (x.pending &&
        elapsed(now, x.directionAt) >= PendingMaxMs) {

        clearTransient(x);
        x.timedOut = true;
    }

    if (!x.pending && x.directionValid &&
        elapsed(now, x.directionAt) >= DirectionMs) {

        x.directionValid = false;
    }

    if (x.confirmed &&
        elapsed(now, x.confirmedAt) >=
            x.confirmationDelay + ConfirmMs) {

        x.confirmed = false;
        x.confirmationDelay = 0;
    }

    if (x.recovered &&
        elapsed(now, x.recoveredAt) >= RecoveryMs) {

        x.recovered = false;
    }
}

inline void recordRequest(
    Context& x,
    int previous,
    int requested,
    uint32_t now
) {
    if (previous < 0 ||
        previous > 100 ||
        requested < 0 ||
        requested > 100 ||
        previous == requested ||
        !x.online ||
        !x.synchronized ||
        !x.sensorOK ||
        x.simulation)
        return;

    x.activityAt = now;

    x.direction =
        requested > previous
        ? Mode::Right
        : Mode::Left;

    x.directionValid = true;
    x.directionAt = now;
    x.pending = true;
    x.requestedValue = requested;
    x.timedOut = false;
    x.confirmed = false;
    x.recovered = false;
}

inline void recordConfirmed(
    Context& x,
    int value,
    uint32_t now
) {
    if (value < 0 || value > 100 ||
        !x.online ||
        !x.synchronized ||
        !x.sensorOK ||
        x.simulation ||
        !x.pending ||
        value != x.requestedValue ||
        elapsed(now, x.directionAt) >= PendingMaxMs)
        return;

    const uint32_t directionAge =
        elapsed(now, x.directionAt);

    x.confirmationDelay =
        x.directionValid &&
        directionAge < DirectionMs
        ? DirectionMs - directionAge
        : 0;

    x.value = value;
    x.pending = false;
    x.requestedValue = -1;
    x.timedOut = false;
    x.confirmed = true;
    x.confirmedAt = now;
}

} // namespace MatrixContext
