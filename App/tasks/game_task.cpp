#include "game_task.hpp"

#include "../types.hpp"

/* Step 1: skeleton of the 20 ms loop. The Game object is added in step 2. */
void GameTask::run()
{
    TickType_t wake = xTaskGetTickCount();
    GameStatus status = {0, LightState::Day};
    for (;;)
    {
        vTaskDelayUntil(&wake, pdMS_TO_TICKS(20));

        InputEvent input;
        while (xQueueReceive(inputQueue, &input, 0) == pdTRUE)
        {
        }
        const ICommand* command;
        while (xQueueReceive(commandQueue, &command, 0) == pdTRUE)
        {
        }
        LightState light;
        if (xQueuePeek(lightMailbox, &light, 0) == pdTRUE)
        {
            status.light = light;
        }

        ++status.tick;
        xQueueOverwrite(statusMailbox, &status);
    }
}
