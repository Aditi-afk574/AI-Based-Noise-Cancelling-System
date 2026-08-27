#include <stdio.h>
#include "pico/stdlib.h"
#include "adaptive_filter.h"
#include "audio_io.h"

#define BUTTON_PIN 14
#define LED_PIN 25
#define SAMPLE_DELAY_US 125   // ~8 kHz demonstration loop

int main(void) {
    stdio_init_all();

    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
    gpio_pull_up(BUTTON_PIN);

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    audio_io_init();

    adaptive_filter_t filter;
    adaptive_filter_init(&filter, 0.00005f);

    bool noise_cancellation_enabled = true;
    bool last_button_state = true;

    sleep_ms(1000);
    printf("AI-Based Noise Cancelling System Started\n");

    while (true) {
        bool button_state = gpio_get(BUTTON_PIN);

        if (last_button_state && !button_state) {
            noise_cancellation_enabled = !noise_cancellation_enabled;
            printf("Noise cancellation: %s\n",
                   noise_cancellation_enabled ? "ON" : "OFF");
            sleep_ms(150); // simple debounce
        }
        last_button_state = button_state;

        int16_t microphone_sample = audio_read_sample();
        int16_t output_sample;

        if (noise_cancellation_enabled) {
            float anti_noise =
                adaptive_filter_process(&filter, (float)microphone_sample);

            if (anti_noise > 32767.0f) anti_noise = 32767.0f;
            if (anti_noise < -32768.0f) anti_noise = -32768.0f;

            output_sample = (int16_t)anti_noise;
            gpio_put(LED_PIN, 1);
        } else {
            output_sample = 0;
            gpio_put(LED_PIN, 0);
        }

        audio_write_sample(output_sample);
        sleep_us(SAMPLE_DELAY_US);
    }
}
