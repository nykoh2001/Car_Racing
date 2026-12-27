#include "combo_detector.hpp"

bool ComboDetector::onEvent(const GameEvent& event)
{
    /* A skipped number means an event was lost, possibly a miss: start over. */
    if (event.sequence != expectedSequence)
    {
        reset();
    }
    expectedSequence = event.sequence + 1;

    if (event.type == GameEvent::Type::GameStarted || event.type == GameEvent::Type::ItemMissed)
    {
        reset();
        return false;
    }
    if (event.type != GameEvent::Type::ItemCollected)
    {
        return false;
    }

    if (count == NEEDED) // keep only the latest three
    {
        for (int i = 1; i < NEEDED; ++i)
        {
            collectedTicks[i - 1] = collectedTicks[i];
        }
        --count;
    }
    collectedTicks[count++] = event.tick;

    if (count == NEEDED && event.tick - collectedTicks[0] <= WINDOW_TICKS)
    {
        reset();
        return true;
    }
    return false;
}

void ComboDetector::reset()
{
    count = 0;
}
