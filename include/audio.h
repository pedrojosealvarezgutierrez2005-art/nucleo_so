#ifndef AUDIO_H
#define AUDIO_H
#include "types.h"
void audio_init(void);
void audio_beep(u32 freq,u32 ms);
void audio_play_pcm(const i16 *data,u32 len,u32 rate);
#endif
