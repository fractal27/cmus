#ifndef ALGOS_SDEF_H
#define ALGOS_SDEF_H

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <errno.h>
#define unlikely(x)  __builtin_expect(!!(x),0)
#define likely(x)    __builtin_expect(!!(x),1)

#define DIE(x) {\
       perror(x);\
       abort();\
     }

#define darray(type) struct {\
                    type* items;\
                    u64 count;\
                    u64 size;\
                  }

#define darray_init(type, da, size_to_alloc) do {\
                        da.items = malloc(size_to_alloc * sizeof(type));\
                        da.count = 0;\
                        da.size = size_to_alloc;\
                  } while(0);



typedef uint64_t u64;
typedef uint32_t u32;
typedef uint16_t u16;
typedef uint8_t  u8;

typedef int64_t i64;
typedef int32_t i32;
typedef int16_t i16;
typedef int8_t  i8;
typedef float   f32;
typedef double  f64;

typedef darray(u32) darray_u32;
typedef darray(i32) darray_i32;
typedef darray(f32) darray_f32;
typedef darray(f64) darray_f64;

#endif // ALGOS_SDEF_H


