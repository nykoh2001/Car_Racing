#include "blackbox_recorder.hpp"

void BlackboxRecorder::record(const GameEvent& event)
{
    records.push(event);
}

BlackboxData BlackboxRecorder::snapshot() const
{
    BlackboxData data = {};
    const size_t size = records.size();
    if (size == 0)
    {
        return data;
    }
    data.overTick = records.at(size - 1).tick;

    size_t start = 0;
    while (start < size && data.overTick - records.at(start).tick > WINDOW_TICKS)
    {
        ++start;
    }
    /* Only the newest entries fit on the screen. */
    if (size - start > BlackboxData::MAX_ENTRIES)
    {
        data.omitted = static_cast<uint8_t>(size - start - BlackboxData::MAX_ENTRIES);
        start = size - BlackboxData::MAX_ENTRIES;
    }
    for (size_t i = start; i < size; ++i)
    {
        const GameEvent& event = records.at(i);
        data.entries[data.count].type = event.type;
        data.entries[data.count].age = static_cast<uint8_t>(data.overTick - event.tick);
        ++data.count;
    }
    return data;
}

void BlackboxRecorder::reset()
{
    records.clear();
}
