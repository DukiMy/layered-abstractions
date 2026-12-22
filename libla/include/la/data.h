/*
 * data.c
 */

#ifndef LA_DATA_H
#define LA_DATA_H

#include <la/error.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct Data Data;

Data*
init_data(const void* dp,
          size_t len,
          void (*display)(const void*));

int
display_data(const Data* data);

int
destroy_data(Data* data);

void
display_int(const void* val);

void
display_double(const void* val);

void
display_string(const void* val);

#endif /* ifndef LA_DATA_H */
