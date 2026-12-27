/*
 * data_ops.h 
 */

#ifndef DATA_OPS_H
#define DATA_OPS_H

#include <la/data.h>

typedef int (*CompareFn)(
  const void* lhs,
  const void* rhs
);

typedef void (*DisplayFn)(
  const void* value
);

typedef struct DataOps {
  CompareFn compare;
  DisplayFn display;
} DataOps;

int
compare_int(const void* lhs, const void* rhs);

void
display_int(const void* value);

int
compare_dbl(const void* lhs, const void* rhs);

void
display_dbl(const void* value);

int
compare_strlen(const void* lhs, const void* rhs);

void
display_str(const void* value);

int
display_data(const Data* value,
             const DataOps* ops);

int
compare_data(const Data* lhs,
             const Data* rhs,
             const DataOps* ops,
             int* order);

const Data*
max_data(const Data* lhs,
         const Data* rhs,
         const DataOps* ops);


extern const DataOps LA_INT_OPS;
extern const DataOps LA_DOUBLE_OPS;
extern const DataOps LA_STRING_LEN_OPS;

#endif /* ifndef DATA_OPS_H */
