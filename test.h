#ifndef LIB_TST_H
#define LIB_TST_H

#include <time.h>
#include <stdio.h>

#define PRINT_EXECTIME_INIT \
    struct timespec start, end;\
    double elapsed_time;

#define PRINT_EXECTIME_START \
    clock_gettime(CLOCK_MONOTONIC, &start); \

#define PRINT_EXECTIME_END(s) \
    clock_gettime(CLOCK_MONOTONIC, &end);\
    elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;\
    if (elapsed_time < 0.001) {\
        sprintf(s,"%5.2f μs", elapsed_time * 1000000);\
    } else if (elapsed_time < 1) {\
        sprintf(s,"%5.2f ms", elapsed_time * 1000);\
    } else if (elapsed_time < 60) {\
        sprintf(s,"%4.2f s", elapsed_time);\
    } else if (elapsed_time < 3600) {\
        sprintf(s,"%4.2f min", elapsed_time / 60);\
    } else if (elapsed_time < 86400) {\
        sprintf(s,"%4.1f h", elapsed_time / 3600);\
    } else {\
        sprintf(s,"%5.1f days", elapsed_time / 86400);\
    }

#define TINIT(log_file) \
              FILE* file = fopen((log_file),"w");\
              char s[32];\
              stdlog_if_not_set(file);\
              PRINT_EXECTIME_INIT;\
              printf("      (Initiali..) \e[2m%s\e[0m","log_file");\
              fflush(stdout);\
              PRINT_EXECTIME_START;\
              TASSERT(file != NULL);\
              TEND(s);


#define TSTART(x) printf("      (Running..) \e[2m%s\e[0m",(x));\
                  fflush(stdout);\
                  PRINT_EXECTIME_START;

#define TEND(s) \
       PRINT_EXECTIME_END(s);\
       printf("\r\e[42m OK  \e[0m (%10s) \n",s);

#define TASSERT_EQ(x,y,type_spec_x,type_spec_y) \
       if((x)!=(y)){\
              fprintf(stderr,"\r\e[41m ERR \e[0m \n Assertion %s failed, instead \n%s -> " type_spec_x "\n%s -> " type_spec_y "\n", #x " == " #y, #x, x, #y, y);\
              exit(1);\
       }

#define TASSERT(x) \
       if(!(x)){\
              fprintf(stderr,"\r\e[41m ERR \e[0m \n Assertion %s failed", #x);\
              exit(1);\
       }


void test_wav();



#endif // LIB_TST_H
