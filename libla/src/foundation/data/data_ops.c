/*
 * data_ops.c
 */
#include <la/data.h>
#include <la/data_ops.h>
#include <la/error.h>
#include <la/log.h>

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

/**
 * Usage: 'return compare_int(&a, &b) >= 0 ? a : b;'
 */
static int
compare_int(const void* lhs, const void* rhs)
{
  const int a = *(const int*)lhs;
  const int b = *(const int*)rhs;

  return (a > b) - (a < b);
}

static int 
display_int(const void* value)
{
  return printf("%d", *(const int*)value);
}


/**
 * Usage: 'return compare_dbl(&a, &b) >= 0 ? a : b;'
 */
static int
compare_dbl(const void* lhs, const void* rhs)
{
  const double a = *(const double*)lhs;
  const double b = *(const double*)rhs;

  return (a > b) - (a < b);
}

static int
display_dbl(const void* value)
{
  return printf("%lf", *(const double*)value);
}

static int
compare_strlen(const void* lhs, const void* rhs)
{
  const size_t a = strlen((const char*)lhs);
  const size_t b = strlen((const char*)rhs);

  return (a > b) - (a < b);
}

static int
display_str(const void* value)
{
  return printf("%s", (const char*)value);
}

/**
 * Upon successfull display operation, a number representing
 * the successfully printed bytes minus the null terminator is 
 * returned. In any other case, a negative number us returned,
 */
int
display_data(const Data* data,
             const DataOps* ops)
{
  if (data == NULL ||
      ops == NULL ||
      ops->display == NULL)
  {
    la_set_errno(LA_INVALID_ARGUMENT);
    (void)LA_LOG_STDERR(LA_INVALID_ARGUMENT);

    return -1;
  }

  return ops->display(data->val);
}

/**
 * The function returns a 1 if 'lhs' is greater than 'rhs',
 * a 0 if they are equal or a -1 of 'lhs' is lesser than 'rhs'.
 *
 * Usage: 
 *   int order = 0;
 *   if (compare_data(lhs, rhs, DataOps, order))
 *     Data* greatest = (order >= 0) ? lhs : rhs;
 */
int
compare_data(const Data* lhs,
             const Data* rhs,
             const DataOps* ops,
             int* order);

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

