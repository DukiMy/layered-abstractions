/*
 * data.c
 */

#include <la/error.h>
#include <stdbool.h>
#include <stdlib.h>
#include <la/data.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>

struct Data {
  void* val;
  size_t len;
  void (*display)(const void*);
};

Data*
init_data(const void* abstr_p,
          size_t len,
          void (*display)(const void*))
{
  if (abstr_p == NULL || len == 0)
  {
    LOG_STDERR(EINVAL, __LINE__ - 2);
    return NULL;
  }

  Data* data = malloc(sizeof *data);

  if (data == NULL)
  {
    LOG_STDERR(ENOMEM, __LINE__ - 2);
    return NULL;
  }

  data->val = malloc(len);

  if (data->val == NULL)
  {
    free(data);
    LOG_STDERR(ENOMEM, __LINE__ - 2);
    return NULL;
  }

  if (display == NULL)
  {
    free(data);
    LOG_STDERR(EINVAL, __LINE__ - 2);
    return NULL;
  }

  memcpy(data->val, abstr_p, len);
  data->len = len;
  data->display = display;

  return data;
}

int
display_data(const Data* data)
{
  if (data == NULL || data->display == NULL)
  {
    return false;
  }

  data->display(data->val);

  return true;
}

int
destroy_data(Data* data)
{
  if (data == NULL)
  {
    LOG_STDERR(EINVAL, __LINE__ - 2);
    return false;
  }

  free(data->val);
  free(data);

  return true;
}

void
display_int(const void* val)
{
  if (val == NULL)
  {
    LOG_STDERR(EINVAL, __LINE__ - 2);
    return;
  }

  printf("%d\n", *(const int*)val);
}

void
display_double(const void* val)
{
  if (val == NULL)
  {
    LOG_STDERR(EINVAL, __LINE__ - 2);
    return;
  }

  printf("%f\n", *(const double*)val);
}

void
display_string(const void* val)
{
  if (val == NULL)
  {
    LOG_STDERR(EINVAL, __LINE__ - 2);
    return;
  }

  printf("%s\n", (const char*)val);
}

