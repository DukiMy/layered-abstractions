/*
 * stack.c 
 */

#include <la/error.h>
#include <la/log.h>
#include <la/stack.h>
#include <la/single_link_node.h>
#include <stdlib.h>
#include <la/data.h>

struct Stack {
  SingleLinkNode* top;
  size_t size;
};

Stack*
init_stack(void)
{
  Stack* to_init = malloc(sizeof(Stack));

  if (to_init == NULL)
  {
    la_set_errno(LA_OUT_OF_MEMORY);
    (void)LA_LOG_STDERR(LA_OUT_OF_MEMORY);
    return NULL;
  }

  to_init->top = NULL;
  to_init->size = 0;

  return to_init;
}

int
push(Stack* to_push, SingleLinkNode* node)
{
  if (to_push == NULL || node == NULL)
  {
    la_set_errno(LA_NO_DATA);
    (void)LA_LOG_STDERR(LA_NO_DATA);
    return false;
  }
  // Abort for duplicate node-insertions.
  if (node == to_push->top)
  {
    la_set_errno(LA_INVALID_ARGUMENT);
    (void)LA_LOG_STDERR(LA_INVALID_ARGUMENT);
    return false;
  }

  if (!assign_next(node, to_push->top))
  {
    la_set_errno(LA_INVALID_ARGUMENT);
    (void)LA_LOG_STDERR(LA_INVALID_ARGUMENT);
    return false;
  }
  
  to_push->top = node;
  to_push->size += 1;

  return true;
}

SingleLinkNode*
pop(Stack* to_pop)
{
  if (to_pop->size == 0)
  {
    la_set_errno(LA_NO_DATA);
    (void)LA_LOG_STDERR(LA_NO_DATA);
    return NULL;
  }

  SingleLinkNode* popped = to_pop->top;
  to_pop->top = get_next(popped);

  if (!assign_next(popped, NULL))
  {
    la_set_errno(LA_NO_DATA);
    (void)LA_LOG_STDERR(LA_NO_DATA);
    return NULL;
  }

  to_pop->size -= 1;

  return popped;
}

Data*
stack_peek(Stack* to_peek)
{
  if (to_peek->size == 0)
  {
    return NULL;
  }

  return get_data(to_peek->top);
}

size_t
get_size(Stack* to_measure)
{
  return to_measure->size;
}

int
destroy_stack(Stack* to_destroy)
{
  while (to_destroy->size > 0) {
    if (! destroy_node(pop(to_destroy)))
    {
      return false;
    }
  }

  free(to_destroy);
  return true;
}
