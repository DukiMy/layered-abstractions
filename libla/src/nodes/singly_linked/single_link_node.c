/*
 * node.c 
 *
 * Singly linked node.
 */

#include <la/error.h>
#include <la/log.h>
#include <la/single_link_node.h>
#include <la/data.h>
#include <stdlib.h>

struct SingleLinkNode {
  Data* val;
  SingleLinkNode* next;
};

SingleLinkNode*
init_node(Data* data)
{
  if (data == NULL)
  {
    la_set_errno(LA_NO_DATA);
    (void)LA_LOG_STDERR(LA_NO_DATA);
    return NULL;
  }

  SingleLinkNode* new = malloc(sizeof(SingleLinkNode));
  if (new == NULL)
  {
    la_set_errno(LA_OUT_OF_MEMORY);
    (void)LA_LOG_STDERR(LA_OUT_OF_MEMORY);
    return NULL;
  }
  new->val = data;
  new->next = NULL;

  return new;
}

SingleLinkNode*
get_next(SingleLinkNode* current)
{
  return current->next;
}

Data*
get_data(SingleLinkNode* provider)
{
  return provider->val;
}

int
assign_val(SingleLinkNode* assign_to, Data* to_assign)
{
  if (assign_to == NULL)
  {
    la_set_errno(LA_NO_DATA);
    (void)LA_LOG_STDERR(LA_NO_DATA);
    return false;
  }

  assign_to->val = to_assign;

  return true;
}

int
assign_next(SingleLinkNode* assign_to, SingleLinkNode* to_assign)
{
  if (assign_to == NULL)
  {
    la_set_errno(LA_NO_DATA);
    (void)LA_LOG_STDERR(LA_NO_DATA);
    return false;
  }

  assign_to->next = to_assign;

  return true;
}

int
destroy_node(SingleLinkNode* to_destroy)
{
  if (to_destroy == NULL) {
    la_set_errno(LA_NO_DATA);
    (void)LA_LOG_STDERR(LA_NO_DATA);

    return false;
  }

  if (!destroy_data(to_destroy->val))
  {
    return false;
  }

  free(to_destroy);

  return true;
}

int
destroy_next(SingleLinkNode* current)
{
  if (current == NULL)
  {
    la_set_errno(LA_INVALID_ARGUMENT);
    (void)LA_LOG_STDERR(LA_INVALID_ARGUMENT);
    return false;
  }

  SingleLinkNode* victim = current->next;
  current->next = victim->next;

  if (!destroy_node(victim))
  {
    return false;
  }

  return true;
}

