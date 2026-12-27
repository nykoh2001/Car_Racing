#include "app.hpp"

#include "drivers/adc_bus.hpp"
#include "tasks/combo_task.hpp"
#include "tasks/game_task.hpp"
#include "tasks/input_task.hpp"
#include "tasks/logger_task.hpp"
#include "types.hpp"
#include "util/uart_log.hpp"

#include "main.h"

namespace
{
AppQueues queues;

/* Higher number = higher priority. The generated GUI task runs at 24 (osPriorityNormal). */
constexpr UBaseType_t PRIORITY_INPUT = 40;
constexpr UBaseType_t PRIORITY_GAME = 32;
constexpr UBaseType_t PRIORITY_COMBO = 16;
constexpr UBaseType_t PRIORITY_LOGGER = 8;

void require(bool ok, const char* what)
{
    if (!ok)
    {
        uartLog("FATAL: %s failed\r\n", what);
        __disable_irq();
        for (;;)
        {
        }
    }
}
} // namespace

const AppQueues& appQueues()
{
    return queues;
}

void App_Start(void)
{
    /* Peripherals first: after the first FreeRTOS call some interrupts stay masked until the scheduler starts. */
    const bool uartOk = uartLogInit();
    const bool adcOk = AdcBus::init();
    uartLog("\r\n=== Car Racing boot (uart=%d adc=%d) ===\r\n", uartOk, adcOk);
    require(adcOk, "ADC init");

    queues.input = xQueueCreate(8, sizeof(InputEvent));
    queues.command = xQueueCreate(4, sizeof(const ICommand*));
    queues.lightMailbox = xQueueCreate(1, sizeof(LightState));
    queues.statusMailbox = xQueueCreate(1, sizeof(GameStatus));
    queues.combo = xQueueCreate(16, sizeof(GameEvent));
    queues.log = xQueueCreate(16, sizeof(GameEvent));
    queues.blackboxMailbox = xQueueCreate(1, sizeof(BlackboxData));
    require(queues.input && queues.command && queues.lightMailbox && queues.statusMailbox && queues.combo &&
                queues.log && queues.blackboxMailbox,
            "queue create");

    /* Function-local statics: static lifetime, constructed after the queues exist. */
    static InputTask inputTask(queues.input, queues.lightMailbox);
    static GameTask gameTask(queues.input, queues.command, queues.lightMailbox, queues.statusMailbox, queues.combo,
                             queues.log);
    static ComboTask comboTask(queues.combo, queues.command);
    static LoggerTask loggerTask(queues.log, queues.blackboxMailbox);

    require(inputTask.start("Input", 512, PRIORITY_INPUT), "Input task");
    require(gameTask.start("Game", 512, PRIORITY_GAME), "Game task");
    require(comboTask.start("Combo", 384, PRIORITY_COMBO), "Combo task");
    require(loggerTask.start("Logger", 512, PRIORITY_LOGGER), "Logger task");
}
