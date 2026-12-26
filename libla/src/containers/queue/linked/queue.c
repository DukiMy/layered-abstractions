#include <la/data.h>
#include <la/queue.h>
#include <la/single_link_node.h>
#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>

struct Queue {
  SingleLinkNode* front;
  SingleLinkNode* back;
};

/**
 * +-------+------+    +------------+------------+
 * | front | back | -> | front      | back       |
 * | NULL  | NULL | -> | first_node | first_node |
 * +-------+------+    +------------+------------+
 */
Queue*
init_queue(Data* val)
{
  // Validate arg.
  if (val == NULL)
  {
    // log EINVAL
    return NULL;
  }

  Queue* new_queue = malloc(sizeof(Queue));
  // Validate successfull memory allocation.
  if (new_queue == NULL)
  {
    // Log ENOMEM
    return NULL;
  }

  SingleLinkNode* first_node = init_node(val);
  // Validate successfull node initialization.
  if (first_node == NULL)
  {
    // destroy the queue.
    free(new_queue); // TODO: Replace with destroy function.
    return NULL;
  }
  
  new_queue->front = first_node;
  new_queue->back = first_node;

  return new_queue;
}

int
enqueue(Queue* queue, SingleLinkNode* enqueued_node)
{
  // Separate the parameter checks.
  if (queue == NULL || enqueued_node == NULL)
  {
    // Log EINVAL.
    return false;
  }

  if (get_next(enqueued_node) != NULL)
  {
    // log error signifying illegal assignment of node which is not decoupled.
    return false;
  }

  if (queue_peek(queue) != NULL)
  {
    // Log error for malformed queue.
    // TODO: Discard the queue safely.
    //       May need API redesign because the caller has a pointer to freed memory.
    return false;
  }

  if (queue->back == enqueued_node || queue->front == enqueued_node)
  {
    return false;
  }

  (void)assign_next(queue->back, enqueued_node);

  queue->back = enqueued_node;

  return true;
}

SingleLinkNode*
dequeue(Queue* queue)
{
  if (queue == NULL)
  {
    // Log EINVAL
    return NULL;
  }


  if (queue->front == NULL)
  {
    // Signals empty list.
    return NULL;
  }

  SingleLinkNode* dequeued_node = queue->front;

  // If last -> front becomes null, and thus empty.
  queue->front = get_next(dequeued_node);
  if (queue->front == NULL) {
    // Fixes the dangling backpointer.
    queue->back = NULL;
  }

  // returns stdbool, what should true and false signal?
  // False is only given if the first argument is NULL,
  // and that is aleready checked.
  // TODO: API needs redesign.
  (void)assign_next(dequeued_node, NULL);

  return dequeued_node;
}

Data*
queue_peek(Queue* queue)
{
  if (queue == NULL)
  {
    // log EINVAL
    return NULL;
  }

  if (queue->front == NULL)
  {
    // Log nodata
    return NULL;
  }

  return get_data(queue->front);
}

int
destroy_queue(Queue* queue)
{
  SingleLinkNode* victim_node = queue->front;
  while (victim_node != NULL)
  {
    SingleLinkNode* temp = get_next(victim_node);
    (void)destroy_node(victim_node);
    victim_node = temp;
  }

  free(queue);

  return true;
}
