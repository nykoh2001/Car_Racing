#include "logger_task.hpp"

#include "../types.hpp"
#include "../util/uart_log.hpp"

/* Step 1: prints events. BlackboxRecorder is added in step 6. */
void LoggerTask::run()
{
    uartLog("Logger ready\r\n");
    for (;;)
    {
        GameEvent event;
        if (xQueueReceive(logQueue, &event, portMAX_DELAY) == pdTRUE)
        {
            uartLog("EVT type=%u tick=%lu seq=%lu\r\n", static_cast<unsigned>(event.type),
                    static_cast<unsigned long>(event.tick), static_cast<unsigned long>(event.sequence));
        }
    }
}
