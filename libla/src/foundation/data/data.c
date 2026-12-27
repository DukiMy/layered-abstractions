/*
 * data.c
 */

#include <la/data.h>
#include <la/error.h>
#include <la/log.h>

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Data {
  void* val;
  size_t len;
  void (*display)(const void*);
  void* (*compare)(const void*, const void*);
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
  data->display = display;

  return data;
}

int
display_data(const Data* data)
{
  if (data == NULL || data->display == NULL)
  {
    la_set_errno(LA_INVALID_ARGUMENT);
    (void)LA_LOG_STDERR(LA_INVALID_ARGUMENT);
    return false;
  }

  data->display(data->val);

  return true;
}

void*
compare_data(const Data* lhs, const Data* rhs)
{
  if ((lhs == NULL || lhs->compare == NULL) || 
      (rhs == NULL || rhs->compare == NULL))
  {
    la_set_errno(LA_INVALID_ARGUMENT);
    (void)LA_LOG_STDERR(LA_INVALID_ARGUMENT);
    return NULL;
  }

  return lhs->compare(lhs->val, rhs->val);
}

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

void
display_int(const void* val)
{
  if (val == NULL)
  {
    la_set_errno(LA_INVALID_ARGUMENT);
    (void)LA_LOG_STDERR(LA_INVALID_ARGUMENT);
    return;
  }

  printf("%d\n", *(const int*)val);
}

void
display_double(const void* val)
{
  if (val == NULL)
  {
    la_set_errno(LA_INVALID_ARGUMENT);
    (void)LA_LOG_STDERR(LA_INVALID_ARGUMENT);
    return;
  }

  printf("%f\n", *(const double*)val);
}

void
display_string(const void* val)
{
  if (val == NULL)
  {
    la_set_errno(LA_INVALID_ARGUMENT);
    (void)LA_LOG_STDERR(LA_INVALID_ARGUMENT);
    return;
  }

  printf("%s\n", (const char*)val);
}

int
compare_int(const void* rhs, const void* lhs)
{
  const int a = *(const int*)lhs;
  const int b = *(const int*)rhs;

  return (a > b) - (a < b);
}

