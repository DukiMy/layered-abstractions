#ifndef DOUBLE_LINK_NODE_H
#define DOUBLE_LINK_NODE_H

#include "data.h"
#include <stdbool.h>

typedef struct DoubleLinkNode DoubleLinkNode;

/**
 * Initiates and assigns memory to the node 
 * structure and it's cononents.
 *
 * The one who catches the 'DoubleLinkNode' pointer
 * is responsible for it.
 */
DoubleLinkNode*
init_node(Data*);

/**
 * Gets the 'DoubleLinkNode' right of the DoubleLinkNode 
 * pointer argument.
 */
DoubleLinkNode*
get_right(DoubleLinkNode* current);

/**
 * Gets the 'DoubleLinkNode' left of the DoubleLinkNode 
 * pointer argument.
 */
DoubleLinkNode*
get_left(DoubleLinkNode* current);

/**
 * Gets the datapointer of the node argument.
 *
 * Returns a stdbool false if unsuccessfull.
 */
Data*
get_val(DoubleLinkNode* provider);

/**
 * Sets a Data pointer to the current DoubleLinkNode.
 *
 * Returns a stdbool false if unsuccessfull.
 */
int
set_val(DoubleLinkNode* current, Data* to_assign);

int
destroy_node(DoubleLinkNode* victim);

#endif /* ifndef DOUBLE_LINK_NODE_H */
