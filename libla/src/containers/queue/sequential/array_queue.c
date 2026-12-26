#include <la/array_queue.h>
#include <la/data.h>
#include <stdlib.h>

struct QueueHead {
  Data** front;
  Data** back;
  size_t size;
};

QueueHead*
init_array_queue(size_t size)
{
  QueueHead* arr = malloc(sizeof(QueueHead));

  arr->size = size;
  arr->front = (Data**)malloc(sizeof(Data*) * size);
  arr->back = arr->front;

  return arr;
}

int
a_enqueue(QueueHead* arr, Data* data)
{
   arr->back += sizeof(Data*);
}

// Data*
// a_dequeue(QueueHead* head);
//
// Data*
// a_queue_peel(QueueHead* head);
//
// int
// destroy_a_queue(QueueHead* victim);

/*

   F                             B
┌────┬────┬────┬────┬────┬────┬────┐
│    │    │    │    │    │    │    │
└────┴────┴────┴────┴────┴────┴────┘
├┴┴┴┴┼┴┴┴┴┼┴┴┴┴┼┴┴┴┴┼┴┴┴┴┼┴┴┴┴┼┴┴┴┴┤











 */
