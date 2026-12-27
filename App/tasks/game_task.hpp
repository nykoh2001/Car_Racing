#ifndef GAME_TASK_HPP
#define GAME_TASK_HPP

#include "../game/game.hpp"
#include "FreeRTOS.h"
#include "queue.h"
#include "task.hpp"

class GameTask : public Task
{
public:
    GameTask(QueueHandle_t inputQueue, QueueHandle_t commandQueue, QueueHandle_t lightMailbox,
             QueueHandle_t statusMailbox)
        : inputQueue(inputQueue), commandQueue(commandQueue), lightMailbox(lightMailbox), statusMailbox(statusMailbox)
    {
    }

private:
    void run() override;

    Game game;
    QueueHandle_t inputQueue;
    QueueHandle_t commandQueue;
    QueueHandle_t lightMailbox;
    QueueHandle_t statusMailbox;
};

#endif
