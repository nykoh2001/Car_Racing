#ifndef COMBO_DETECTOR_HPP
#define COMBO_DETECTOR_HPP

#include "../types.hpp"

/* Three collected items within 10 s with no miss in between make a combo. */
class ComboDetector
{
public:
    bool onEvent(const GameEvent& event); // true when this event completes a combo
    void reset();

private:
    static const int NEEDED = 3;
    static const uint32_t WINDOW_TICKS = 500; // 10 s of 20 ms game ticks

    uint32_t collectedTicks[NEEDED] = {};
    int count = 0;
    uint32_t expectedSequence = 0;
};

#endif
