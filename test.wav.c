#include "test.h"
#include "defs.h"
#include "log.h"
#include "wav.h"
#include <assert.h>

#define DURATION 6

void test_wav(){
       i32 data[DURATION * WAV_BASE_FREQUENCY];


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
       TSTART("write wav data to buffer");
              wav_data_write_f32(data, DURATION * WAV_BASE_FREQUENCY, WAV_BASE_FREQUENCY);
              LOG_INFO("Wrote %u bytes of data to buffer\n", WAV_BASE_FREQUENCY*DURATION);
       TEND(s);
       TSTART("write wav-info to file");
              FILE* f2 = fopen("test.wav","wb");
              wav_write(info, f2);
              fclose(f2);
       TEND(s)

       TSTART("verify file(read)");
              f2 = fopen("test.wav","rb");
              u32 fsize;
              struct wav_info info_read;
              TASSERT(wav_read(&info_read, &fsize, f2));
              TASSERT_EQ(fsize, info.duration * info.frequency * sizeof(u16) + 44, "%u", "%lu");

              TASSERT_EQ(info_read.chunk_size, info.chunk_size, "%u", "%u");
              TASSERT_EQ(info_read.audio_format, info.audio_format, "%hu", "%hu");
              TASSERT_EQ(info_read.nchannels, info.nchannels, "%hu", "%hu");
              TASSERT_EQ(info_read.duration, info.duration, "%hu", "%hu");
              TASSERT_EQ(info_read.frequency, info.frequency, "%u", "%u");
              TASSERT_EQ(info_read.bytes_per_sec, info.bytes_per_sec, "%u", "%u");
              TASSERT_EQ(info_read.bytes_per_block, info.bytes_per_block, "%hu", "%hu");
              TASSERT_EQ(info_read.bits_per_sample, info.bits_per_sample, "%hu", "%hu");
       TEND(s);
}
