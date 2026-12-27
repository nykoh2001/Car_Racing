#ifndef BLACKBOX_RECORDER_HPP
#define BLACKBOX_RECORDER_HPP

#include "../types.hpp"
#include "ring_buffer.hpp"

/* Keeps recent events and extracts the last 5 seconds. Used only from LoggerTask. */
class BlackboxRecorder
{
public:
    void record(const GameEvent& event);
    BlackboxData snapshot() const; // the 5 s before the newest event
    void reset();

private:
    static const uint32_t WINDOW_TICKS = 250; // 5 s of 20 ms game ticks
    /* 25 events per second for 5 s, far more than a player and the road can produce. */
    static const size_t CAPACITY = 128;

    RingBuffer<GameEvent, CAPACITY> records;
};

#endif
