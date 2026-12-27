#ifndef ADC_BUS_HPP
#define ADC_BUS_HPP

/* ADC1 shared by both sensors. Initialized once, read only from InputTask after that. */
namespace AdcBus
{
enum class Channel
{
    JoystickX, // PA5, ADC1_IN5
    Light      // PC3, ADC1_IN13
};

bool init();

/* Average of several samples (0..4095), or -1 on a conversion error. Takes about 0.2 ms. */
int read(Channel channel);
} // namespace AdcBus

#endif
