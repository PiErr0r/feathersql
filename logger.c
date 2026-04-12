#include <stdarg.h>
#include <stdio.h>

#include "helpers.h"
#include "logger.h"


void fsql_logger(LogLevel log_level, const char *fmt, ...)
{
    switch (log_level) {
        case LOG_INFO:
            fprintf(stderr, "\033[34m[INFO]\033[m ");
            break;
        case LOG_WARN:
            fprintf(stderr, "\033[33m[WARNING]\033[m ");
            break;
        case LOG_ERROR:
            fprintf(stderr, "\033[31m[ERROR]\033[m ");
            break;
        case LOG_CRITICAL: /* fallthrough */
        default:
            UNREACHABLE("fsql_logger");
    }

    va_list args;
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    fputs("\n", stderr);
}

