#include <la/data.h>
#include <la/error.h>
#include <la/log.h>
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
    la_set_errno(LA_INVALID_ARGUMENT);
    (void)LA_LOG_STDERR(LA_INVALID_ARGUMENT);
    return NULL;
  }

  Queue* new_queue = malloc(sizeof(Queue));
  // Validate successfull memory allocation.
  if (new_queue == NULL)
  {
    la_set_errno(LA_OUT_OF_MEMORY);
    (void)LA_LOG_STDERR(LA_OUT_OF_MEMORY);
    return NULL;
  }

  SingleLinkNode* first_node = init_node(val);
  if (first_node == NULL)
  {
    destroy_queue(new_queue);
    return NULL;
  }
  
  new_queue->front = first_node;
  new_queue->back = first_node;

  return new_queue;
}

int
enqueue(Queue* queue, SingleLinkNode* enqueued_node)
{
  if (queue == NULL || enqueued_node == NULL)
  {
    la_set_errno(LA_INVALID_ARGUMENT);
    (void)LA_LOG_STDERR(LA_INVALID_ARGUMENT);
    return false;
  }

  /* Stops the enqueueing of nodes that are not decoupled.
     Good for catching nodes that are already enqueued. */
  if (get_next(enqueued_node) != NULL)
  {
    la_set_errno(LA_CANCELED);
    (void)LA_LOG_STDERR(LA_CANCELED);
    return false;
  }

  /* Explicitly forbidding the enqeueuing of an alreade enqueued node. */
  if (queue->back == enqueued_node || queue->front == enqueued_node)
  {
    la_set_errno(LA_CANCELED);
    (void)LA_LOG_STDERR(LA_CANCELED);
    return false;
  }

  /* If the queue is empty... */
  if (queue->back == NULL)
  {
    /* Enqueue at the front, and theres nothing to add to next.*/
    queue->front = enqueued_node;
  }
  /* Assign the node to tha next of back, and check success. */
  else if (!assign_next(queue->back, enqueued_node))
  {
    /* Can not assign next of back -> Abort the operation. */
    la_set_errno(LA_CANCELED);
    (void)LA_LOG_STDERR(LA_CANCELED);
    return false;
  }

  /* And finally set the node to the back of the queue. */
  queue->back = enqueued_node;

  return true;
}

SingleLinkNode*
dequeue(Queue* queue)
{
  if (queue == NULL)
  {
    la_set_errno(LA_INVALID_ARGUMENT);
    (void)LA_LOG_STDERR(LA_INVALID_ARGUMENT);
    return NULL;
  }


  /* Impossible to dequeue an empty list. */
  if (queue->front == NULL)
  {
    la_set_errno(LA_NO_DATA);
    (void)LA_LOG_STDERR(LA_NO_DATA);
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
  // and that is already checked.
  // TODO: API needs redesign.
  (void)assign_next(dequeued_node, NULL);

  return dequeued_node;
}

Data*
queue_peek(Queue* queue)
{
  if (queue == NULL)
  {
    la_set_errno(LA_INVALID_ARGUMENT);
    (void)LA_LOG_STDERR(LA_INVALID_ARGUMENT);
    return NULL;
  }

  if (queue->front == NULL)
  {
    la_set_errno(LA_NO_DATA);
    (void)LA_LOG_STDERR(LA_NO_DATA);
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
