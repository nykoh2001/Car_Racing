#include "combo_task.hpp"

#include "../game/commands.hpp"
#include "../util/diagnostics.hpp"
#include "../util/uart_log.hpp"

void ComboTask::run()
{
    for (;;)
    {
        GameEvent event;
        if (xQueueReceive(comboQueue, &event, portMAX_DELAY) == pdTRUE && detector.onEvent(event))
        {
            const ICommand* command = &comboCommand;
            if (xQueueSend(commandQueue, &command, 0) != pdTRUE)
            {
                ++Diag::counters.comboCommandDrops;
                uartLog("command queue drops (Combo)=%lu\r\n",
                        static_cast<unsigned long>(Diag::counters.comboCommandDrops));
            }
        }
    }
}
