#include <la/double_link_node.h>
#include <la/data.h>
#include <stdlib.h>

struct DoubleLinkNode {
  Data* val;
  DoubleLinkNode* right;
  DoubleLinkNode* left;
};

DoubleLinkNode*
init_node(Data* current_val)
{
  if (current_val == NULL)
  {
    // TODO: Log EINVAL.
    return NULL;
  }

  DoubleLinkNode* new_node = malloc(sizeof(DoubleLinkNode));
  if (new_node == NULL)
  {
    // Log ENOMEM
    return NULL;
  }

  new_node->right = NULL;
  new_node->left = NULL;
  new_node->val = current_val;

  return new_node;
}

DoubleLinkNode*
get_right(DoubleLinkNode* current)
{
  if (current == NULL)
  {
    // log EINVAL.
    return NULL;
  }

  return current->right;
}

DoubleLinkNode*
get_left(DoubleLinkNode* current)
{
  if (current == NULL)
  {
    // log EINVAL.
    return NULL;
  }

  return current->left;
}

Data*
get_val(DoubleLinkNode* provider)
{
  if (provider == NULL)
  {
    // logg EINVAL
    return NULL;
  }

  if (provider->val == NULL)
  {
    // log EINVAL with distinction for data being empty,
    return NULL;
  }

  return provider->val;
}

int
set_val(DoubleLinkNode* current, Data* to_assign)
{
  if (current == NULL || to_assign == NULL)
  {
    // Log EINVAL
    return false;
  }

  current->val = to_assign;

  return true;
}

int
destroy_node(DoubleLinkNode* victim)
{
  if (victim == NULL)
  {
    // Node is already empty, but log EINVAL 
    // due to lack of discipline.
    return false;
  }

  free(victim->val);
  free(victim);

  return true;
}

