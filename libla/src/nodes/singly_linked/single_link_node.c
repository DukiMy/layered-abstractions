/*
 * node.c 
 *
 * Singly linked node.
 */

#include <la/single_link_node.h>

struct SingleLinkNode {
  Data* val;
  SingleLinkNode* next;
};

SingleLinkNode*
init_node(Data* data)
{
  if (data == NULL)
  {
    LOG_STDERR(ENODATA, __LINE__ - 2);
    return NULL;
  }

  SingleLinkNode* new = NULL;

  if ((new = malloc(sizeof(SingleLinkNode))) == NULL)
  {
    LOG_STDERR(ENOMEM, __LINE__ - 2);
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
    LOG_STDERR(ENODATA, __LINE__ - 2);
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
    LOG_STDERR(ENODATA, __LINE__ - 2);
    return false;
  }

  assign_to->next = to_assign;

  return true;
}

int
destroy_node(SingleLinkNode* to_destroy)
{
  if (to_destroy == NULL) {
    LOG_STDERR(ENODATA, __LINE__ - 2);

    return false;
  }

  destroy_data(to_destroy->val);

  free(to_destroy);

  return true;
}

int
destroy_next(SingleLinkNode* current)
{
  if (current == NULL)
  {
    LOG_STDERR(EINVAL, __LINE__ - 2);
    return false;
  }

  SingleLinkNode* victim = current->next;
  current->next = victim->next;
  destroy_node(victim);

  return true;
}

