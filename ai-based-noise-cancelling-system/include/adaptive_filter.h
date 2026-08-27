#ifndef ADAPTIVE_FILTER_H
#define ADAPTIVE_FILTER_H

#include <stdint.h>

#define FILTER_TAPS 32

typedef struct {
    float weights[FILTER_TAPS];
    float reference[FILTER_TAPS];
    float mu;
} adaptive_filter_t;

void adaptive_filter_init(adaptive_filter_t *filter, float learning_rate);
float adaptive_filter_process(adaptive_filter_t *filter, float input);

#endif
