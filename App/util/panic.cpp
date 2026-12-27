#include "../app.hpp"
#include "uart_log.hpp"

#include "FreeRTOS.h"
#include "task.h"
#include "stm32f4xx_hal.h"

/* The one place where the firmware stops on an unrecoverable error: interrupts off,
 * the reason on the UART. */
static void halt(const char* reason, const char* detail)
{
    __disable_irq();

    uartLogPanic("\r\nPANIC: ");
    uartLogPanic(reason);
    uartLogPanic(detail);
    uartLogPanic("\r\n");
    for (;;)
    {
    }
}

extern "C" void App_Panic(const char* reason)
{
    halt(reason, "");
}

/* FreeRTOS hooks, enabled in FreeRTOSConfig.h. */
extern "C" void vApplicationStackOverflowHook(TaskHandle_t, char* taskName)
{
    halt("stack overflow in task ", taskName);
}

extern "C" void vApplicationMallocFailedHook(void)
{
    halt("FreeRTOS heap exhausted", "");
}
