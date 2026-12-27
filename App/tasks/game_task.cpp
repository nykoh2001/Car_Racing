#include "game_task.hpp"

#include "../game/commands.hpp"
#include "../util/uart_log.hpp"

void GameTask::run()
{
    uint32_t drops = 0;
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
            command->execute(game);
        }
        LightState light;
        if (xQueuePeek(lightMailbox, &light, 0) == pdTRUE)
        {
            game.setLight(light);
        }

        game.update();
        publisher.flush();

        if (publisher.comboDrops() + publisher.logDrops() != drops)
        {
            drops = publisher.comboDrops() + publisher.logDrops();
            uartLog("event queue drops combo=%lu log=%lu\r\n", static_cast<unsigned long>(publisher.comboDrops()),
                    static_cast<unsigned long>(publisher.logDrops()));
        }

        xQueueOverwrite(statusMailbox, &game.status());
    }
}
