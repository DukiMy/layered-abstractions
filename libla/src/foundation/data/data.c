/*
 * data.c
 */

#include <la/data.h>
#include <la/data_ops.h>
#include <la/error.h>
#include <la/log.h>

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Data {
  void* val;
  size_t len;
};

Data*
init_data(const void* abstr_p,
          size_t len,
          void (*display)(const void*))
{
  if (abstr_p == NULL || len == 0 || display == NULL)
  {
    la_set_errno(LA_INVALID_ARGUMENT);
    (void)LA_LOG_STDERR(LA_INVALID_ARGUMENT);
    return NULL;
  }

  Data* data = malloc(sizeof *data);

  if (data == NULL)
  {
    la_set_errno(LA_OUT_OF_MEMORY);
    (void)LA_LOG_STDERR(LA_OUT_OF_MEMORY);
    return NULL;
  }

  data->val = malloc(len);

  if (data->val == NULL)
  {
    free(data);
    la_set_errno(LA_OUT_OF_MEMORY);
    (void)LA_LOG_STDERR(LA_OUT_OF_MEMORY);
    return NULL;
  }

  memcpy(data->val, abstr_p, len);
  data->len = len;

  return data;
}

int
display_data(const Data* value);

int
compare_data(const Data* lhs,
             const Data* rhs,
             const DataOps* ops,
             int* order);

const Data*
max_data(const Data* lhs,
         const Data* rhs,
         const DataOps* ops);

int
destroy_data(Data* data)
{
  if (data == NULL)
  {
    la_set_errno(LA_INVALID_ARGUMENT);
    (void)LA_LOG_STDERR(LA_INVALID_ARGUMENT);
    return false;
  }

  free(data->val);
  free(data);

  return true;
}

