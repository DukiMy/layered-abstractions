#ifndef LA_LOG_H
#define LA_LOG_H

#include <la/error.h>
#include <stdio.h>

/* Requires a writable stream and valid strings. Preserves errno on return.
 * Returns fprintf's character count or a negative value on failure.
 * Buffered output may still fail on flush or close. */
int la_log_error(FILE *stream, LaError error, const char *name,
                 const char *file, int line, const char *function);

#define LA_LOG_ERROR(stream, err) \
  la_log_error((stream), (err), #err, __FILE__, __LINE__, __func__)

#define LA_LOG_STDERR(err) LA_LOG_ERROR(stderr, err)

#endif
