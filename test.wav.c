#include "test.h"
#include "log.h"
#include "wav.h"
#include <math.h>
#include <assert.h>

#define DURATION 6

void
test_wav(){
       i32 data[DURATION * WAV_BASE_FREQUENCY];

       wav_data_write_f32(data, WAV_BASE_FREQUENCY*3, WAV_BASE_FREQUENCY);

       struct wav_info info = {
              .chunk_size = 24,
              .audio_format = WAV_Format_PCM_Integer,
              .nchannels = 1,
              .duration = DURATION,
              .frequency = WAV_BASE_FREQUENCY,
              .bytes_per_sec = WAV_BASE_FREQUENCY*sizeof(u16)*1,
              .bytes_per_block = sizeof(u16)*1,
              .bits_per_sample = sizeof(u16)*8,
              .data = (union wav_info_data){.int_fmt = data}
       };

       TINIT("test-wav.log");
       TSTART("write wav file");

       FILE* f2 = fopen("test.wav","wb");
       wav_write(info, f2);
       fclose(f2);
       TEND(s);
}
