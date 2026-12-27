#include "uart_log.hpp"

#include "FreeRTOS.h"
#include "semphr.h"
#include "task.h"
#include "stm32f4xx_hal.h"

#include <stdarg.h>
#include <stdio.h>

namespace
{
UART_HandleTypeDef huart1;
StaticSemaphore_t mutexStorage;
SemaphoreHandle_t mutex = nullptr;
bool ready = false;
} // namespace

bool uartLogInit()
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_USART1_CLK_ENABLE();

    GPIO_InitTypeDef gpio = {};
    gpio.Pin = GPIO_PIN_9 | GPIO_PIN_10;
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Pull = GPIO_PULLUP;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    gpio.Alternate = GPIO_AF7_USART1;
    HAL_GPIO_Init(GPIOA, &gpio);

    huart1.Instance = USART1;
    huart1.Init.BaudRate = 115200;
    huart1.Init.WordLength = UART_WORDLENGTH_8B;
    huart1.Init.StopBits = UART_STOPBITS_1;
    huart1.Init.Parity = UART_PARITY_NONE;
    huart1.Init.Mode = UART_MODE_TX_RX;
    huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart1.Init.OverSampling = UART_OVERSAMPLING_16;
    mutex = xSemaphoreCreateMutexStatic(&mutexStorage);
    ready = HAL_UART_Init(&huart1) == HAL_OK && mutex != nullptr;
    return ready;
}

void uartLog(const char* format, ...)
{
    if (!ready)
    {
        return;
    }
    char line[96];
    va_list args;
    va_start(args, format);
    int length = vsnprintf(line, sizeof(line), format, args);
    va_end(args);
    if (length <= 0)
    {
        return;
    }
    if (length >= static_cast<int>(sizeof(line)))
    {
        length = sizeof(line) - 1;
    }

    const bool running = xTaskGetSchedulerState() == taskSCHEDULER_RUNNING;
    if (running)
    {
        xSemaphoreTake(mutex, portMAX_DELAY);
    }
    HAL_UART_Transmit(&huart1, reinterpret_cast<uint8_t*>(line), static_cast<uint16_t>(length), 20);
    if (running)
    {
        xSemaphoreGive(mutex);
    }
}
