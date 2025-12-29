#include <math.h>
#include <assert.h>
#include <stdio.h>
#include "wav.h"
#include "log.h"
#include "defs.h"

static char wav_const_filetypeblocid[] = "RIFF"; // 4
static char wav_const_fileformatid[] = "WAVE";
static char wav_const_formatblockid[] = "fmt ";
static char wav_const_datablockid[] = "data";


bool
is_little_endian(){
       u32 x = 0x12345678;
       u8 *p = (u8*)&x;

       if (*p == 0x12) {
              return false;
       }
       return true;
}


void reverse_bytes(uint8_t *data, size_t len) {
       uint8_t *start = data;
       uint8_t *end = data + len - 1;

       while (start < end) {
              uint8_t temp = *start;
              *start = *end;
              *end = temp;
              start++;
              end--;
       }
}



void write_le_16(FILE* f, u16 n, const char* label) {
       LOG_DEBUG("Writing \"%s\" [%zu] '%hu'\n", label, sizeof(u16), n);
       if(f != NULL){
              if(!__builtin_expect(is_little_endian(),1)){
                     reverse_bytes((u8*)&n, sizeof(u16));
                     fwrite(&n, sizeof(u16), 1, f);
              } else {
                     fwrite(&n, sizeof(u16), 1, f);
              }
       }
}

void write_le_32(FILE* f, u32 n, const char* label) {
       LOG_DEBUG("Writing \"%s\" [%zu] '%u'\n", label, sizeof(u32), n);
       if(f != NULL){
              if(!__builtin_expect(is_little_endian(),1)){
                     reverse_bytes((u8*)&n, sizeof(u32));
                     fwrite(&n, sizeof(u32), 1, f);
              } else {
                     fwrite(&n, sizeof(u32), 1, f);
              }
       }
}

#define WRITE_LIT_STRING(f,s) if(f) fwrite((s), sizeof(s) - 1, 1, (f));

f32 smoothstep(f32 x){
       return 6 * x * x * (1 - x) * (1 - x);
}

void
wav_data_write_f32(i32* data, u32 nsamples, u32 frequency){
       struct note_t {
              f32 ampl;
              f32 freq;
              f32 start;
              f32 duration;
              bool smoothstep_amplitude;
              bool smoothstep_frequency;
       } notes[] = {
           #include "notes.txt"
       };
       _Static_assert(sizeof(notes), "Notes are not present in the file notes.h(make notes.h)");
       size_t nnotes = sizeof(notes)/sizeof(notes[0]);

       for(u32 i = 0; i < nsamples; i++){
              f32 t = (f32)i / frequency;
              f32 y = 0.0;
              for(u32 j = 0; j < nnotes; j++){
                     if(t > notes[j].start && t < notes[j].start + notes[j].duration){
                            f32 amplitude = notes[j].smoothstep_amplitude? notes[j].ampl * smoothstep((t-notes[j].start)/notes[j].duration) : notes[j].ampl;
                            f32 frequency = notes[j].smoothstep_frequency? notes[j].freq * smoothstep((t-notes[j].start)/notes[j].duration) : notes[j].freq;

                            y += amplitude * (f32)sinf(t * frequency * 2.0f * (float)M_PI);
                     }
              }
              *++data = (i32)(y * 32767.0f);
       }
}

void
wav_write(struct wav_info info, FILE* file){
       // file = NULL;
       u32 num_samples = info.duration * info.frequency;
       u32 file_size = num_samples * sizeof(u16) + 44;
       assert(info.chunk_size > CONSTSIZE_MIN);

       WRITE_LIT_STRING(file, wav_const_filetypeblocid);
       write_le_32(file, file_size - 8, "file_size - 8");
       WRITE_LIT_STRING(file, wav_const_fileformatid);
       WRITE_LIT_STRING(file, wav_const_formatblockid);
       write_le_32(file, info.chunk_size - 8, "chunk_size - 8");
       write_le_16(file, info.audio_format, "audio_format");
       write_le_16(file, info.nchannels, "nchannels");
       write_le_32(file, info.frequency, "frequency");
       write_le_32(file, info.bytes_per_sec, "bytes_per_sec");
       write_le_16(file, info.bytes_per_block, "bytes_per_block");
       write_le_16(file, info.bits_per_sample, "bits_per_sample");
       WRITE_LIT_STRING(file, wav_const_datablockid);
       // write_le_32(file, info.bits_per_sample, "bits_per_sample");
       // take any format, the function won't know.
       LOG_DEBUG("Writing \"data\" [%zu] %p\n", sizeof(u16) * num_samples, info.data.float_fmt);
       fwrite(info.data.float_fmt, sizeof(u16), num_samples, file);
}



