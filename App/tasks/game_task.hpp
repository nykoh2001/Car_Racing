#ifndef GAME_TASK_HPP
#define GAME_TASK_HPP

#include "../game/event_publisher.hpp"
#include "../game/game.hpp"
#include "FreeRTOS.h"
#include "queue.h"
#include "task.hpp"

class GameTask : public Task
{
public:
    GameTask(QueueHandle_t inputQueue, QueueHandle_t commandQueue, QueueHandle_t lightMailbox,
             QueueHandle_t statusMailbox, QueueHandle_t comboQueue, QueueHandle_t logQueue)
        : publisher(comboQueue, logQueue), game(publisher), inputQueue(inputQueue), commandQueue(commandQueue), lightMailbox(lightMailbox), statusMailbox(statusMailbox)
    {
    }

private:
    void run() override;

    EventPublisher publisher; // declared before game, which refers to it
    Game game;
    QueueHandle_t inputQueue;
    QueueHandle_t commandQueue;
    QueueHandle_t lightMailbox;
    QueueHandle_t statusMailbox;
};

#endif
