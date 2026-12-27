#include "adc_bus.hpp"

#include "stm32f4xx_hal.h"

namespace
{
ADC_HandleTypeDef hadc1;
constexpr int SAMPLES = 8;
} // namespace

bool AdcBus::init()
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_ADC1_CLK_ENABLE();

    GPIO_InitTypeDef gpio = {};
    gpio.Mode = GPIO_MODE_ANALOG;
    gpio.Pull = GPIO_NOPULL;
    gpio.Pin = GPIO_PIN_5;
    HAL_GPIO_Init(GPIOA, &gpio);
    gpio.Pin = GPIO_PIN_3;
    HAL_GPIO_Init(GPIOC, &gpio);

    hadc1.Instance = ADC1;
    hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4; // 84 MHz / 4 = 21 MHz
    hadc1.Init.Resolution = ADC_RESOLUTION_12B;
    hadc1.Init.ScanConvMode = DISABLE;
    hadc1.Init.ContinuousConvMode = DISABLE;
    hadc1.Init.DiscontinuousConvMode = DISABLE;
    hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
    hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
    hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
    hadc1.Init.NbrOfConversion = 1;
    hadc1.Init.DMAContinuousRequests = DISABLE;
    hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
    return HAL_ADC_Init(&hadc1) == HAL_OK;
}

int AdcBus::read(Channel channel)
{
    ADC_ChannelConfTypeDef config = {};
    config.Channel = (channel == Channel::JoystickX) ? ADC_CHANNEL_5 : ADC_CHANNEL_13;
    config.Rank = 1;
    config.SamplingTime = ADC_SAMPLETIME_480CYCLES; // long: the CDS divider has a high impedance
    if (HAL_ADC_ConfigChannel(&hadc1, &config) != HAL_OK)
    {
        return -1;
    }

    uint32_t sum = 0;
    for (int i = 0; i < SAMPLES; ++i)
    {
        if (HAL_ADC_Start(&hadc1) != HAL_OK || HAL_ADC_PollForConversion(&hadc1, 2) != HAL_OK)
        {
            HAL_ADC_Stop(&hadc1);
            return -1;
        }
        sum += HAL_ADC_GetValue(&hadc1);
    }
    HAL_ADC_Stop(&hadc1);
    return static_cast<int>(sum / SAMPLES);
}
