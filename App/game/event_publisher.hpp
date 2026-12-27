#ifndef EVENT_PUBLISHER_HPP
#define EVENT_PUBLISHER_HPP

#include "../types.hpp"
#include "FreeRTOS.h"
#include "queue.h"

/* Fans one event out to both consumers. Reading a queue removes the item, so each
 * consumer has its own queue. Used only from GameTask. */
class EventPublisher
{
public:
    EventPublisher(QueueHandle_t comboQueue, QueueHandle_t logQueue) : comboQueue(comboQueue), logQueue(logQueue)
    {
    }

    /* Fills in the sequence number. Never blocks; a full queue drops the event and counts it.
     * GAME_OVER is the exception for the log queue: it is kept and sent again, because
     * the black box cannot be built without it. */
    void publish(GameEvent event);
    void flush(); // retries a kept GAME_OVER; called every game tick

    uint32_t comboDrops() const
    {
        return comboDropCount;
    }
    uint32_t logDrops() const
    {
        return logDropCount;
    }

private:
    QueueHandle_t comboQueue;
    QueueHandle_t logQueue;
    uint32_t sequence = 0;
    uint32_t comboDropCount = 0;
    uint32_t logDropCount = 0;
    GameEvent pendingGameOver = {};
    bool gameOverPending = false;
};

#endif
