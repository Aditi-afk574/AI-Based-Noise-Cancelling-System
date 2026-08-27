#include "audio_io.h"
#include "hardware/adc.h"
#include "hardware/pwm.h"
#include "pico/stdlib.h"

#define AUDIO_ADC_PIN 26
#define AUDIO_ADC_CHANNEL 0
#define AUDIO_PWM_PIN 15
#define PWM_WRAP 4095

void audio_io_init(void) {
    adc_init();
    adc_gpio_init(AUDIO_ADC_PIN);
    adc_select_input(AUDIO_ADC_CHANNEL);

    gpio_set_function(AUDIO_PWM_PIN, GPIO_FUNC_PWM);
    uint slice = pwm_gpio_to_slice_num(AUDIO_PWM_PIN);

    pwm_config config = pwm_get_default_config();
    pwm_config_set_wrap(&config, PWM_WRAP);
    pwm_init(slice, &config, true);
}

int16_t audio_read_sample(void) {
    uint16_t raw = adc_read();              // 0 to 4095
    int32_t centered = (int32_t)raw - 2048; // remove DC midpoint
    return (int16_t)(centered << 4);
}

void audio_write_sample(int16_t sample) {
    int32_t scaled = ((int32_t)sample >> 4) + 2048;

    if (scaled < 0) scaled = 0;
    if (scaled > PWM_WRAP) scaled = PWM_WRAP;

    pwm_set_gpio_level(AUDIO_PWM_PIN, (uint16_t)scaled);
}
