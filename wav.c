#include "wav.h"
#include "defs.h"
#include "log.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>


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


void reverse_bytes(u8 *data, u64 len) {
       u8 *start = data;
       u8 *end = data + len - 1;

       while (start < end) {
              uint8_t temp = *start;
              *start = *end;
              *end = temp;
              start++;
              end--;
       }
}

// if an error occurred, log it to stdlog and then return
// if the file read/write has errored
bool frw_check_error(FILE* f, size_t frw_return, size_t expected_size_rw){
       if(frw_return != expected_size_rw){
              int error = ferror(f);
              if(likely(error)){
                     LOG_ERROR("Read error: %s",strerror(error));
                     clearerr(f);
                     return true;
              }
              if((error = feof(f))){
                     LOG_ERROR("End of file while reading: did the file get truncated?");
                     clearerr(f);
                     return true;
              } 
              LOG_ERROR("Unknown error; return size %lu isn't expected size %lu\n", frw_return, expected_size_rw);
              perror("global errno set to");
       }
       // LOG_DEBUG("OK\n")
       return false;
}


bool
write_le_16(FILE* f, u16 n, const char* label) {
       LOG_DEBUG("Writing \"%s\" [%zu] '%hu'\n", label, sizeof(u16), n);
       if(f != NULL){
              size_t write_return;
              if(unlikely(!is_little_endian())){
                     reverse_bytes((u8*)&n, sizeof(u16));
                     write_return = fwrite(&n, sizeof(u16), 1, f);
              } else {
                     write_return = fwrite(&n, sizeof(u16), 1, f);
              }
              return !frw_check_error(f, write_return, 1);
       }
       return true;
}

bool
write_le_32(FILE* f, u32 n, const char* label) {
       LOG_DEBUG("Writing \"%s\" [%zu] '%u'\n", label, sizeof(u32), n);
       if(f != NULL){
              size_t write_return;
              if(unlikely(!is_little_endian())){
                     reverse_bytes((u8*)&n, sizeof(u32));
                     write_return = fwrite(&n, sizeof(u32), 1, f);
              } else {
                     write_return = fwrite(&n, sizeof(u32), 1, f);
              }
              return !frw_check_error(f, write_return, 1);
       }
       return true;
}

bool
read_le_16(FILE* f, u16* n, const char* label) {
       LOG_DEBUG("Reading \"%s\" [%zu] into '%p'\n", label, sizeof(u16), n);
       if(f != NULL){
              size_t read_return;
              if(unlikely(!is_little_endian())){
                     reverse_bytes((u8*)n, sizeof(u16));
                     read_return = fread(n, sizeof(u16), 1, f);
              } else {
                     read_return = fread(n, sizeof(u16), 1, f);
              }
              return !frw_check_error(f,read_return,1);
       }
       return true;
}

bool
read_le_32(FILE* f, u32* n, const char* label) {
       LOG_DEBUG("Reading \"%s\" [%zu] into '%p'\n", label, sizeof(u32), n);

       if(f != NULL){
              size_t fread_return = 0;
              if(!likely(is_little_endian())){
                     reverse_bytes((u8*)n, sizeof(u32));
                     fread_return = fread(n, sizeof(u32), 1, f);
              } else {
                     fread_return = fread(n, sizeof(u32), 1, f);
              }
              return !frw_check_error(f, fread_return, 1);
       }
       return true;
}

bool write_lit_string(FILE* f,const char* string, size_t size){
       LOG_DEBUG("Writing string literal [%zu] '%s'\n", size, string);
       if(f) {
              size_t write_return = fwrite(string, size - 1, 1, (f));
              return !frw_check_error(f, write_return, 1);
       }
       return true;
}
bool read_lit_string_chk(FILE* f, char* read_string, size_t size) {
       LOG_DEBUG("Reading string literal [%zu] '%s'\n", size, read_string);
       if(f) {
              char s[size];
              int read_return = fread(s, size - 1, 1, (f));
              return !strncmp(s,read_string,size-1)
                  && !frw_check_error(f, read_return, 1);
       }
       return true;
}

static f32 smoothstep(f32 x){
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
              data[i] = (i32)(y * 32767.0f);
       }
}

bool
wav_write(struct wav_info info, FILE* file){
       // file = NULL;
       u32 num_samples = info.duration * info.frequency;
       u32 file_size = num_samples * sizeof(u16) + 44;
       assert(info.chunk_size > CONSTSIZE_MIN);

       if(!write_lit_string(file, wav_const_filetypeblocid, sizeof(wav_const_fileformatid))
        || !write_le_32(file, file_size - 8, "file_size - 8")
        || !write_lit_string(file, wav_const_fileformatid, sizeof(wav_const_fileformatid))
        || !write_lit_string(file, wav_const_formatblockid, sizeof(wav_const_formatblockid))
        || !write_le_32(file, info.chunk_size - 8, "chunk_size - 8")
        || !write_le_16(file, info.audio_format, "audio_format")
        || !write_le_16(file, info.nchannels, "nchannels")
        || !write_le_32(file, info.frequency, "frequency")
        || !write_le_32(file, info.bytes_per_sec, "bytes_per_sec")
        || !write_le_16(file, info.bytes_per_block, "bytes_per_block")
        || !write_le_16(file, info.bits_per_sample, "bits_per_sample")
        || !write_lit_string(file, wav_const_datablockid, sizeof(wav_const_datablockid)))
              return false;
       LOG_INFO("Writing \"data\" [%zu] %p\n", sizeof(u16) * num_samples, info.data.float_fmt);
       return !frw_check_error(file, fwrite(info.data.float_fmt, sizeof(u16), num_samples, file), num_samples);
}

bool
wav_read(struct wav_info* info, u32* file_size, FILE* file){
       // file = NULL;
       assert(info != NULL && "Info parameter cannot be null");
       if(!read_lit_string_chk(file, wav_const_filetypeblocid, sizeof(wav_const_filetypeblocid)))
              return false;
       assert(read_le_32(file, file_size, "file_size - 8"));
       *file_size += 8;

       if(!read_lit_string_chk(file, wav_const_fileformatid, sizeof(wav_const_fileformatid))
        || !read_lit_string_chk(file, wav_const_formatblockid, sizeof(wav_const_formatblockid))
        || !read_le_32(file, &info->chunk_size , "chunk_size - 8"))
              return false;
       info->chunk_size += 8;

       if(!read_le_16(file, &info->audio_format, "audio_format")
        || !read_le_16(file, &info->nchannels, "nchannels")
        || !read_le_32(file, &info->frequency, "frequency")
        || !read_le_32(file, &info->bytes_per_sec, "bytes_per_sec")
        || !read_le_16(file, &info->bytes_per_block, "bytes_per_block")
        || !read_le_16(file, &info->bits_per_sample, "bits_per_sample"))
              return false;
       info->duration = (*file_size - 44) / sizeof(u16) / info->frequency;
       return true;
}

