#include "logger_task.hpp"

#include "../types.hpp"
#include "../util/diagnostics.hpp"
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
    case GameEvent::Type::LaneLeft:
        return "LANE_LEFT";
    case GameEvent::Type::LaneRight:
        return "LANE_RIGHT";
    case GameEvent::Type::SpeedUp:
        return "SPEED_UP";
    }
    return "?";
}
} // namespace

/* Prints events, records them and hands the last 5 s to the GUI at game over. */
void LoggerTask::run()
{
    uartLog("Logger ready\r\n");
    for (;;)
    {
        GameEvent event;
        if (xQueueReceive(logQueue, &event, portMAX_DELAY) == pdTRUE)
        {
            if (event.type == GameEvent::Type::GameStarted)
            {
                recorder.reset();
            }
            recorder.record(event);
            if (event.type == GameEvent::Type::GameOver)
            {
                const BlackboxData data = recorder.snapshot();
                xQueueOverwrite(blackboxMailbox, &data);
                recorder.reset(); // the next game starts empty even if GAME_STARTED is lost
            }
            uartLog("EVT %s tick=%lu seq=%lu\r\n", name(event.type), static_cast<unsigned long>(event.tick),
                    static_cast<unsigned long>(event.sequence));
            if (event.type == GameEvent::Type::GameOver)
            {
                Diag::report();
            }
        }
    }
}
