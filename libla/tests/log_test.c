#include <la/error.h>
#include <la/log.h>
#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
  FILE *out = tmpfile();
  assert(out != NULL);
  errno = ERANGE;
  int n = LA_LOG_ERROR(out, LA_DOMAIN_ERROR);
  assert(errno == ERANGE);
  assert(n > 0);
  rewind(out);
  char line[1024];
  assert(fgets(line, sizeof line, out) != NULL);
  assert(strlen(line) == (size_t)n);
  assert(strstr(line, "main] LA_DOMAIN_ERROR (5): Domain error") != NULL);
  assert(fclose(out) == 0);

  la_set_errno(LA_DOMAIN_ERROR);
  assert(errno == EDOM);
  n = LA_LOG_STDERR(LA_DOMAIN_ERROR);
  assert(errno == EDOM);
  assert(n > 0);

#ifdef __linux__
  out = fopen("/dev/full", "w");
  assert(out != NULL);
  assert(setvbuf(out, NULL, _IONBF, 0) == 0);
  errno = EDOM;
  n = LA_LOG_ERROR(out, LA_NO_DATA);
  assert(errno == EDOM);
  assert(n < 0);
  assert(ferror(out));
  (void)fclose(out);
#endif
  puts("Logging tests passed");
  return 0;
}
