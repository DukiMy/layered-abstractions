#include <la/log.h>
#include <la/error.h>
#include <errno.h>
#include <stdio.h>

int la_log_error(FILE *stream, LaError error, const char *name,
                 const char *file, int line, const char *function)
{
  const int saved_errno = errno;
  const int result = fprintf(stream, "[%s:%d @ %s] %s (%d): %s\n",
                             file, line, function, name, (int)error,
                             la_strerror(error));
  errno = saved_errno;
  return result;
}
