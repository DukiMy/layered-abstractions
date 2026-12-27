#ifndef LA_ERROR_H
#define LA_ERROR_H

typedef enum {
  LA_SUCCESS = 0,
  LA_INVALID_ARGUMENT = 1,
  LA_OUT_OF_MEMORY = 2,
  LA_NO_DATA = 3,
  LA_OUT_OF_RANGE = 4,
  LA_DOMAIN_ERROR = 5,
  LA_CANCELED = 6,
  LA_NOT_IMPLEMENTED = 7
} LaError;

/* Positive native code, zero for success, -1 if unavailable. */
int
la_to_errno(LaError error);
const char
*la_strerror(LaError error);

/* Only assign errno for a mapped failure. */
void
la_set_errno(LaError error);

#endif
