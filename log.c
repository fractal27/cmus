#include "log.h"

static FILE* stdlog; // global is bad. static is fine?

void
stdlog_if_not_set(FILE* file){
       if(file != NULL) {
              stdlog = file;
       }
}

FILE*
stdlog_get(void){
       return stdlog;
}
