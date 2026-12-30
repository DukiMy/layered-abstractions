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

typedef int (*DisplayFn)(
  const void* value
);

typedef struct DataOps {
  CompareFn compare;
  DisplayFn display;
} DataOps;

int
display_data(const Data* data,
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


const Data*
max_data(const Data* lhs,
         const Data* rhs,
         const DataOps* ops);

extern const DataOps LA_INT_OPS;
extern const DataOps LA_DOUBLE_OPS;
extern const DataOps LA_STRING_LEN_OPS;

#endif /* ifndef DATA_OPS_H */
