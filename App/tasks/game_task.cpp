#include "game_task.hpp"

#include "../util/uart_log.hpp"

void GameTask::run()
{
    /* Step 2 only: start at boot and restart 3 s after a crash. Step 3 replaces this with touch buttons. */
    constexpr uint32_t RESTART_TICKS = 150;
    uint32_t overTicks = 0;
    game.start();

    TickType_t wake = xTaskGetTickCount();
    for (;;)
    {
        vTaskDelayUntil(&wake, pdMS_TO_TICKS(20));

        InputEvent input;
        while (xQueueReceive(inputQueue, &input, 0) == pdTRUE)
        {
            game.handleInput(input);
        }
        const ICommand* command;
        while (xQueueReceive(commandQueue, &command, 0) == pdTRUE)
        {
        }
        LightState light;
        if (xQueuePeek(lightMailbox, &light, 0) == pdTRUE)
        {
            game.setLight(light);
        }

        const GameState before = game.status().state;
        game.update();
        if (before == GameState::Running && game.status().state == GameState::Over)
        {
            uartLog("GAME OVER tick=%lu\r\n", static_cast<unsigned long>(game.status().tick));
            overTicks = 0;
        }
        if (game.status().state == GameState::Over && ++overTicks >= RESTART_TICKS)
        {
            game.restart();
        }

        xQueueOverwrite(statusMailbox, &game.status());
    }
}
