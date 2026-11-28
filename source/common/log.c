#include "include/common/log.h"

#include <stdarg.h>
#include <stdio.h>


void pesec_log(const char* format, ...)
{
    va_list args = {0};

    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);

    fputc('\n', stderr);
    fflush(stderr);
}
