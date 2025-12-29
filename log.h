#ifndef ALGS_LOG_H
#define ALGS_LOG_H

#include <stdio.h>
#include <time.h>


#ifdef DEBUG
#define LOG_BASE(log_level_str, format, ...) do {\
                struct timespec ts;\
                FILE* stdlog = stdlog_get();\
                clock_gettime(CLOCK_REALTIME,&ts);\
                fprintf(stdlog,"[ %3jd.%3ld] ",((intmax_t)ts.tv_sec % 3600) / 60, ts.tv_nsec / 1000000);\
                fprintf(stdlog, __BASE_FILE__ ": %d :" log_level_str format, __LINE__ __VA_OPT__(,) __VA_ARGS__);\
                fflush(stdlog);\
       } while(0);
#else 

#define LOG_BASE(log_level_str, format, ...) do {\
                struct timespec ts;\
                clock_gettime(CLOCK_REALTIME,&ts);\
                fprintf(stdlog_get(),"[ %3jd.%3ld] ",((intmax_t)ts.tv_sec % 3600) / 60, ts.tv_nsec / 1000000);\
                fprintf(stdlog_get(), __BASE_FILE__ ": " log_level_str format __VA_OPT__(,) __VA_ARGS__);\
       } while(0);
#endif

#ifndef DEBUG
#define LOG_DEBUG(...)
#else  // DEBUG_MODE
#define LOG_DEBUG(format, ...)       LOG_BASE("(\e[34mDEBUG\e[0m) ", format __VA_OPT__(,) __VA_ARGS__) 
#endif // DEBUG_MODE
#define LOG_INFO(format, ...)        LOG_BASE("(\e[1mINFO\e[0m)  ", format __VA_OPT__(,) __VA_ARGS__) 
#define LOG_NOTICE(format, ...)      LOG_BASE("(\e[33mNOTICE\e[0m)", format __VA_OPT__(,) __VA_ARGS__) 
#define LOG_WARNING(format, ...)     LOG_BASE("(\e[33;1mWARN\e[0m)  ", format __VA_OPT__(,) __VA_ARGS__) 
#define LOG_ERROR(format, ...)       LOG_BASE("(\e[31mERROR\e[0m) ", format __VA_OPT__(,) __VA_ARGS__)

 
void
stdlog_if_not_set(FILE* file);

FILE*
stdlog_get(void);

#endif // ALGS_LOG_H
