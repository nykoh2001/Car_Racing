#include "game_task.hpp"

#include "../game/commands.hpp"
#include "../util/uart_log.hpp"

void GameTask::run()
{
    TickType_t wake = xTaskGetTickCount();
    for (;;)
    {
        vTaskDelayUntil(&wake, pdMS_TO_TICKS(20));

        const GameState before = game.status().state;

        InputEvent input;
        while (xQueueReceive(inputQueue, &input, 0) == pdTRUE)
        {
            game.handleInput(input);
        }
        const ICommand* command;
        while (xQueueReceive(commandQueue, &command, 0) == pdTRUE)
        {
            command->execute(game);
        }
        LightState light;
        if (xQueuePeek(lightMailbox, &light, 0) == pdTRUE)
        {
            game.setLight(light);
        }

        game.update();

        const GameState state = game.status().state;
        if (state != before)
        {
            uartLog("%s tick=%lu\r\n", state == GameState::Over ? "GAME OVER" : "GAME START",
                    static_cast<unsigned long>(game.status().tick));
        }

        xQueueOverwrite(statusMailbox, &game.status());
    }
}
