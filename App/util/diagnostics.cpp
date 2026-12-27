#include "diagnostics.hpp"

#include "uart_log.hpp"

#include "FreeRTOS.h"
#include "task.h"
#include "stm32f4xx_hal.h"

namespace Diag
{
Counters counters = {};

void init()
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

uint32_t now()
{
    return DWT->CYCCNT | 1u; // 0 means "no input yet"
}

uint32_t usSince(uint32_t stamp)
{
    return (DWT->CYCCNT - stamp) / (SystemCoreClock / 1000000u);
}

static void printLatency(const char* name, const Latency& latency)
{
    uartLog("latency %s: n=%lu avg=%luus max=%luus\r\n", name, static_cast<unsigned long>(latency.count),
            static_cast<unsigned long>(latency.count ? latency.totalUs / latency.count : 0),
            static_cast<unsigned long>(latency.maxUs));
}

void report()
{
    static TaskStatus_t tasks[12];
    const UBaseType_t count = uxTaskGetSystemState(tasks, 12, nullptr);

    uartLog("--- report ---\r\n");
    for (UBaseType_t i = 0; i < count; ++i)
    {
        /* The smallest amount of stack that has ever been left. */
        uartLog("stack free %-12s %5u B\r\n", tasks[i].pcTaskName,
                static_cast<unsigned>(tasks[i].usStackHighWaterMark * sizeof(StackType_t)));
    }
    uartLog("heap free %u B, lowest %u B\r\n", static_cast<unsigned>(xPortGetFreeHeapSize()),
            static_cast<unsigned>(xPortGetMinimumEverFreeHeapSize()));
    uartLog("drops input=%lu cmdGui=%lu cmdCombo=%lu\r\n", static_cast<unsigned long>(counters.inputDrops),
            static_cast<unsigned long>(counters.guiCommandDrops),
            static_cast<unsigned long>(counters.comboCommandDrops));
    uartLog("drops combo=%lu log=%lu uartLines=%lu\r\n", static_cast<unsigned long>(counters.comboEventDrops),
            static_cast<unsigned long>(counters.logEventDrops), static_cast<unsigned long>(uartLogDrops()));
    printLatency("input->game", counters.toGame);
    printLatency("input->gui ", counters.toGui);
}
} // namespace Diag
