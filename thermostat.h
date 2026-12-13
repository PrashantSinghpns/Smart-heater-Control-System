#pragma once

namespace heater {
enum class State { Waiting, Heating, Idle, Overheat, Fault };
constexpr float startC = 27.0f;
constexpr float stopC = 28.0f;
constexpr float tripC = 45.0f;

inline State next(State previous, float c) {
    // Preserve the trip until reset, even across a sensor outage.
    if (previous == State::Overheat) return previous;
    if (!(c >= -40 && c <= 80)) return State::Fault;
    if (c >= tripC) return State::Overheat;
    if (c <= startC || (previous == State::Heating && c < stopC))
        return State::Heating;
    return State::Idle;
}

inline int bars(State state, float c) {
    if (state != State::Heating || !(c >= -40 && c < stopC)) return 0;
    int count = static_cast<int>(stopC - c);
    return count > 10 ? 10 : (count < 1 ? 1 : count);
}
} // namespace heater
