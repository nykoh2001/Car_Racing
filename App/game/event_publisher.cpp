#include "event_publisher.hpp"

void EventPublisher::publish(GameEvent event)
{
    event.sequence = sequence++; // advances even when a send fails, so consumers can see the gap
    if (xQueueSend(comboQueue, &event, 0) != pdTRUE)
    {
        ++comboDropCount;
    }
    if (xQueueSend(logQueue, &event, 0) != pdTRUE)
    {
        ++logDropCount;
    }
}
