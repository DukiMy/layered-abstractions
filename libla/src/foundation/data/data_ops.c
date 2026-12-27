/*
 * data_ops.c
 */
#include <la/data_ops.h>
#include <la/data.h>
#include <stdio.h>
#include <string.h>

const DataOps LA_INT_OPS = {
  .compare = compare_int,
  .display = display_int
};

const DataOps LA_DOUBLE_OPS = {
  .compare = compare_dbl,
  .display = display_dbl
};

const DataOps LA_STRING_LEN_OPS = {
  .compare = compare_strlen,
  .display = display_str
};

/**
 * Usage: 'return compare_int(&a, &b) >= 0 ? a : b;'
 */
int
compare_int(const void* lhs, const void* rhs)
{
  const int a = *(const int*)lhs;
  const int b = *(const int*)rhs;

  return (a > b) - (a < b);
}

void
display_int(const void* value)
{
  printf("%d", *(const int*)value);
}


/**
 * Usage: 'return compare_dbl(&a, &b) >= 0 ? a : b;'
 */
int
compare_dbl(const void* lhs, const void* rhs)
{
  const double a = *(const double*)lhs;
  const double b = *(const double*)rhs;

  return (a > b) - (a < b);
}

void
display_dbl(const void* value)
{
  printf("%lf", *(const double*)value);
}

/**
 * Usage: 'return compare_strlen(a, b) >= 0 ? a : b;'
 */
int
compare_strlen(const void* lhs, const void* rhs)
{
  const size_t a = strlen((const char*)lhs);
  const size_t b = strlen((const char*)rhs);

  return (a > b) - (a < b);
}

void
display_str(const void* value)
{
  printf("%s", (const char*)value);
}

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

