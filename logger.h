#ifndef FSQL_LOGGER_H
#define FSQL_LOGGER_H

#define fsql_log(log_level, format, ...)\
    fsql_logger(log_level, "%s@%d in function %s: "format, __FILE__, __LINE__, __func__ __VA_OPT__(,) __VA_ARGS__)

typedef enum {
    LOG_INFO,
    LOG_WARN,
    LOG_ERROR,
    LOG_CRITICAL,
} LogLevel;

void fsql_logger(LogLevel log_level, const char *fmt, ...);


#endif // FSQL_LOGGER_H
