/*
 * data.c
 */
#ifndef LA_DATA_H
#define LA_DATA_H

#include <stdlib.h>

typedef struct Data {
  void* val;
  size_t len;
} Data;

/**
 * Whoever initialized this object, also owns it.
 * 
 * Must be checked for NULL return value. If NULL 
 * has been returned, consider the operation a failure.
 * See errorlog for failure specifics.
 *
 * Should be namelessly instantiated at entry to the 
 * container, e.g. queue, stack, etc.
 *
 * Should be destroyed at exit.
 *
 * Ensures alocation of memory for the object and its
 * constituents if the return value is non-NULL.
 * Valiedates the pointer being empty and the length 
 * neing zero.
 */
Data*
init_data(const void* abstr_p,
          size_t len);

/**
 * Allthough a NULL pointer can be sent to 
 * 'free()', this will return a false 
 * boolean and an error will be logged with
 * EINVAL as errno.
 */
int
destroy_data(Data* data);

#endif /* ifndef LA_DATA_H */
