#ifndef WAV_F_H
#define WAV_F_H
#include "defs.h"
#include <stdio.h>

#define CONSTSIZE_MIN            8
#define WAV_CHUNK_SIZE           0x10
#define WAV_SIZE_NR_CHANNELS     2 // u16
#define WAV_BASE_FREQUENCY       44100
#define WAV_SIZE_FREQUENCY       4 // u32
#define WAV_SIZE_BYTE_PER_SEC    2 // u16
#define WAV_SIZE_BYTE_PER_BLOCK  2 // u16
#define WAV_SIZE_BYTE_PER_SAMPLE 2 // u16
#define WAV_SIZE_DATA            4

enum audio_format {
       WAV_Format_PCM_Integer = 1,
       WAV_Format_IEEE_Float  = 3
};

struct wav_info {
       u32 chunk_size;
       u16 audio_format;
       u16 nchannels;
       u16 duration;
       u32 frequency;
       u32 bytes_per_sec;
       u16 bytes_per_block;
       u16 bits_per_sample;
       union wav_info_data { 
              i32* int_fmt;
              f32* float_fmt;
       } data;

};

extern void
wav_data_write_f32(i32* data, u32 nsamples, u32 frequency);

extern bool
wav_write(struct wav_info info, FILE* file);

extern bool
wav_read(struct wav_info* info, u32* file_size, FILE* file);

#endif // WAV_F_H
