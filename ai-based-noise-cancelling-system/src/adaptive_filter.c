#include "adaptive_filter.h"

void adaptive_filter_init(adaptive_filter_t *filter, float learning_rate) {
    filter->mu = learning_rate;

    for (int i = 0; i < FILTER_TAPS; i++) {
        filter->weights[i] = 0.0f;
        filter->reference[i] = 0.0f;
    }
}

/*
 * LMS adaptive filter demonstration.
 * The incoming microphone sample is stored as the reference signal.
 * The filter estimates the noise and returns an inverted estimate
 * that can be used as the anti-noise output.
 */
float adaptive_filter_process(adaptive_filter_t *filter, float input) {
    for (int i = FILTER_TAPS - 1; i > 0; i--) {
        filter->reference[i] = filter->reference[i - 1];
    }
    filter->reference[0] = input;

    float estimated_noise = 0.0f;
    for (int i = 0; i < FILTER_TAPS; i++) {
        estimated_noise += filter->weights[i] * filter->reference[i];
    }

    float error = input - estimated_noise;

    for (int i = 0; i < FILTER_TAPS; i++) {
        filter->weights[i] += filter->mu * error * filter->reference[i];
    }

    return -estimated_noise;
}
