/*
 * data.c
 */

#include <stdbool.h>
#include <stdlib.h>

#include "error.h"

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

