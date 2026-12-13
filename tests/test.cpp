#include <cassert>
#include <cmath>
#include "../thermostat.h"

int main() {
    using namespace heater;
    assert(next(State::Waiting, NAN) == State::Fault);
    assert(next(State::Waiting, 27.5f) == State::Idle);
    assert(next(State::Idle, 27) == State::Heating);
    assert(next(State::Heating, 27.9f) == State::Heating);
    assert(next(State::Heating, 28) == State::Idle);
    assert(next(State::Heating, NAN) == State::Fault);
    assert(next(State::Fault, 20) == State::Heating);
    assert(next(State::Heating, 45) == State::Overheat);
    assert(next(State::Overheat, 10) == State::Overheat);
    assert(next(State::Overheat, NAN) == State::Overheat);
    assert(bars(State::Heating, -40) == 10);
    assert(bars(State::Heating, 27.9f) == 1);
    assert(bars(State::Fault, NAN) == 0);
    for (int t = -500; t <= 900; ++t) {
        float c = t / 10.0f;
        State s = next(State::Heating, c);
        assert((s == State::Heating) == (c >= -40 && c < 28));
        assert(bars(s, c) >= 0 && bars(s, c) <= 10);
    }
}
