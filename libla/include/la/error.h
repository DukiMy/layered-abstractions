/*
 * error.h 
 */

#ifndef LA_ERROR_H
#define LA_ERROR_H

#include <errno.h>
#include <stdio.h>
#include <string.h>

#define LOG_STDERR(err, line)             \
  do {                                    \
    const int log_error_code_ = (err);    \
                                          \
    fprintf(stderr,                       \
            "[%s:%d @ %s] %s (%d): %s\n", \
            __FILE__,                     \
            (line),                       \
            __func__,                     \
            #err,                         \
            log_error_code_,              \
            strerror(log_error_code_));   \
                                          \
    errno = log_error_code_;              \
  } while (0)

#endif /* ifndef LA_ERROR_H */
