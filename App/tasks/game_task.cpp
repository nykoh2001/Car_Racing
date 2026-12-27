#include "game_task.hpp"

#include "../game/commands.hpp"
#include "../util/diagnostics.hpp"
#include "../util/uart_log.hpp"

void GameTask::run()
{
    uint32_t drops = 0;
    uint32_t inputStamp = 0;
    TickType_t wake = xTaskGetTickCount();
    for (;;)
    {
        vTaskDelayUntil(&wake, pdMS_TO_TICKS(20));

        InputEvent input;
        while (xQueueReceive(inputQueue, &input, 0) == pdTRUE)
        {
            game.handleInput(input);
            Diag::counters.toGame.add(Diag::usSince(input.detectedAt));
            inputStamp = input.detectedAt;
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
        publisher.flush();
        Diag::counters.comboEventDrops = publisher.comboDrops();
        Diag::counters.logEventDrops = publisher.logDrops();

        if (publisher.comboDrops() + publisher.logDrops() != drops)
        {
            drops = publisher.comboDrops() + publisher.logDrops();
            uartLog("event queue drops combo=%lu log=%lu\r\n", static_cast<unsigned long>(publisher.comboDrops()),
                    static_cast<unsigned long>(publisher.logDrops()));
        }

        GameStatus status = game.status();
        status.inputStamp = inputStamp;
        xQueueOverwrite(statusMailbox, &status);
    }
}
