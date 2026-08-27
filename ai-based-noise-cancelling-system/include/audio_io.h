#ifndef AUDIO_IO_H
#define AUDIO_IO_H

#include <stdint.h>

void audio_io_init(void);
int16_t audio_read_sample(void);
void audio_write_sample(int16_t sample);

#endif
