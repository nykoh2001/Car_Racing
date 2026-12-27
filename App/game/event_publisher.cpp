#include "event_publisher.hpp"

void EventPublisher::publish(GameEvent event)
{
    flush(); // keeps the order when the queue has room again
    if (event.type == GameEvent::Type::GameStarted)
    {
        gameOverPending = false; // too late for the previous game
    }

    event.sequence = sequence++; // advances even when a send fails, so consumers can see the gap
    if (xQueueSend(comboQueue, &event, 0) != pdTRUE)
    {
        ++comboDropCount;
    }
    if (xQueueSend(logQueue, &event, 0) != pdTRUE)
    {
        if (event.type == GameEvent::Type::GameOver)
        {
            pendingGameOver = event;
            gameOverPending = true;
        }
        else
        {
            ++logDropCount;
        }
    }
}

void EventPublisher::flush()
{
    if (gameOverPending && xQueueSend(logQueue, &pendingGameOver, 0) == pdTRUE)
    {
        gameOverPending = false;
    }
}
