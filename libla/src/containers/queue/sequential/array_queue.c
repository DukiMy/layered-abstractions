#include <la/array_queue.h>
#include <la/data.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

struct QueueHead {
    Data** base;
    size_t front;
    size_t capacity;
    size_t count;
};

QueueHead*
init_array_queue(size_t size)
{
  if (size == 0 || size > SIZE_MAX / sizeof(Data*))
  {
    // log EINVAL
    return NULL;
  }

  QueueHead* arr = malloc(sizeof(*arr));
  if (arr == NULL)
  {
    // log ENOMEM
    free(arr);
    return NULL;
  }

  arr->base = (Data**)malloc(sizeof(Data*) * size);

  if (arr->base == NULL)
  {
    // log enomem
    free((void*)arr->base);
    return NULL;
  }

  arr->front = 0;
  arr->capacity = size;
  arr->count = 0;

  return arr;
}

int
a_enqueue(QueueHead* arr, Data* data)
{
  if (arr == NULL || data == NULL)
  {
    return false;
  }

  if (arr->count == arr->capacity)
  {
    return false;
  }

  size_t back = (arr->front + arr->count) % arr->capacity;

  arr->base[back] = data;
  arr->count++;

  return true;
}

Data*
a_dequeue(QueueHead* arr)
{
  if (arr == NULL || arr->count == 0)
  {
    return NULL;
  }

  Data* temp = arr->base[arr->front];
  arr->base[arr->front] = NULL;
  arr->front = (arr->front +1) % arr->capacity;

  arr->count--;

  return temp;
}
Data*
a_queue_peek(const QueueHead* arr)
{
  if (arr == NULL || arr->count == 0)
  {
    return NULL;
  }

  return arr->base[arr->front];
}

int
destroy_a_queue(QueueHead* victim)
{
  if (victim == NULL)
  {
    return false;
  }

  Data* temp;

  while((temp = a_dequeue(victim)) != NULL)
  {
    (void)destroy_data(temp);
  }

  free((void*)victim->base);
  free(victim);

  return true;
}

/*
   B
   F                              
┌────┬────┬────┬────┬────┬────┬────┐
│    │    │    │    │    │    │    │
└────┴────┴────┴────┴────┴────┴────┘
├┴┴┴┴┼┴┴┴┴┼┴┴┴┴┼┴┴┴┴┼┴┴┴┴┼┴┴┴┴┼┴┴┴┴┤

 */
