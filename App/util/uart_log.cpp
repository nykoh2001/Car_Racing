#include "uart_log.hpp"

#include "FreeRTOS.h"
#include "stm32f4xx_hal.h"

#include <stdarg.h>
#include <stdio.h>

namespace
{
constexpr uint32_t CAPACITY = 2048; // holds the whole game over report

UART_HandleTypeDef huart1;
char buffer[CAPACITY];
volatile uint32_t head = 0; // next free place, written by the tasks
volatile uint32_t tail = 0; // next byte to send, written by the interrupt
uint32_t drops = 0;
bool ready = false;

void sendPolling(char c)
{
    while ((USART1->SR & USART_SR_TXE) == 0)
    {
    }
    USART1->DR = static_cast<uint8_t>(c);
}
} // namespace

extern "C" void USART1_IRQHandler(void)
{
    if ((USART1->SR & USART_SR_TXE) == 0)
    {
        return;
    }
    if (head != tail)
    {
        USART1->DR = static_cast<uint8_t>(buffer[tail]);
        tail = (tail + 1) % CAPACITY;
    }
    else
    {
        USART1->CR1 &= ~USART_CR1_TXEIE; // nothing left
    }
}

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
    ready = HAL_UART_Init(&huart1) == HAL_OK;

    HAL_NVIC_SetPriority(USART1_IRQn, 6, 0);
    HAL_NVIC_EnableIRQ(USART1_IRQn);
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

    /* A short critical section instead of a mutex: copying takes a few microseconds.
     * BASEPRI holds back priorities 5..15 (USART1 is 6) and leaves more urgent ones, such
     * as the HAL tick, running. This form restores the old value, so it also works before
     * the scheduler starts. */
    const UBaseType_t mask = portSET_INTERRUPT_MASK_FROM_ISR();
    const uint32_t free = (tail + CAPACITY - head - 1) % CAPACITY;
    if (static_cast<uint32_t>(length) <= free)
    {
        for (int i = 0; i < length; ++i)
        {
            buffer[head] = line[i];
            head = (head + 1) % CAPACITY;
        }
        USART1->CR1 |= USART_CR1_TXEIE;
    }
    else
    {
        ++drops;
    }
    portCLEAR_INTERRUPT_MASK_FROM_ISR(mask);
}

uint32_t uartLogDrops()
{
    return drops;
}

void uartLogPanic(const char* text)
{
    if (!ready)
    {
        return;
    }
    while (tail != head)
    {
        sendPolling(buffer[tail]);
        tail = (tail + 1) % CAPACITY;
    }
    while (*text != '\0')
    {
        sendPolling(*text++);
    }
}
