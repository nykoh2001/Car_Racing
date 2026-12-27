#include "logger_task.hpp"

#include "../types.hpp"
#include "../util/uart_log.hpp"

namespace
{
const char* name(GameEvent::Type type)
{
    switch (type)
    {
    case GameEvent::Type::GameStarted:
        return "GAME_STARTED";
    case GameEvent::Type::ItemCollected:
        return "ITEM_COLLECTED";
    case GameEvent::Type::ItemMissed:
        return "ITEM_MISSED";
    case GameEvent::Type::ComboStarted:
        return "COMBO_STARTED";
    case GameEvent::Type::GameOver:
        return "GAME_OVER";
    }
    return "?";
}
} // namespace

/* Prints events. BlackboxRecorder is added in step 6. */
void LoggerTask::run()
{
    uartLog("Logger ready\r\n");
    for (;;)
    {
        GameEvent event;
        if (xQueueReceive(logQueue, &event, portMAX_DELAY) == pdTRUE)
        {
            uartLog("EVT %s tick=%lu seq=%lu\r\n", name(event.type), static_cast<unsigned long>(event.tick),
                    static_cast<unsigned long>(event.sequence));
        }
    }
}
