/*
 * single_link_node.h 
 *
 * Author: Durim Miziraj
 *
 * The functions are documented according to 
 * the postulates of the Hoare triple, wherever
 * applicable.
 */

#ifndef SINGLE_LINK_NODE_H
#define SINGLE_LINK_NODE_H

#include "data.h"
#include "error.h"

#include <stdbool.h>
#include <stdlib.h>

/**
 * A singly linked node at the size of two 
 * pointers.
 */
typedef struct SingleLinkNode SingleLinkNode;

/**
 * The system must have memory to the size of 
 * one Node. Failing to comply will result in 
 * en ENOMEM error and a debug message will be
 * written to stderr.
 *
 * Allocates memory to the size of one Node.
 */
SingleLinkNode*
init_node(Data*);

/**
 * The node must be a singly linked node.
 *
 * Returns the node linked to the current node.
 * If the link points to NULL, then that node 
 * must be asumed to be the last node in the 
 * singly linked data structure.
 *
 * The node must be checked for NULL. 
 */
SingleLinkNode*
get_next(SingleLinkNode* current);

/**
 * The node must not be NULL.
 * The node must have been assigned by 
 * 'int assign_val(Node*, Data*)'.
 * If the link is not assigned, the result will
 * be asumed to be the last node of the data 
 * structure.
 *
 * Returns the node linked to the current one.
 *
 * Returns the linked node or a NULL. When NULL 
 * is returned, it is asumed that the current 
 * node is the last node in the datastructure.
 */
Data*
get_data(SingleLinkNode* provider);

/**
 * The node must not be NULL. The datapointer
 * must not be null.
 * Failing to comply will result in the 
 * function returning an int of value 0.
 *
 * Assigns the memory address of the data.
 *
 * An int of value 1 is returned if assignment
 * was successfull, an int of value 2 otherwise.
 */
int
assign_val(SingleLinkNode* assign_to, Data* to_assign);

/**
 * The node must not be NULL, the datapointer 
 * must not be NULL.
 * Failing to comply will result in the 
 * function returning a 0.
 *
 * Assigns a memomry address to the data 
 * pointer.
 *
 * Returns 1 if assignment was successfull, 
 * returns a 0 otherwise.
 */
int
assign_next(SingleLinkNode* assign_to, SingleLinkNode* to_assign);

/**
 * The Node and its datapointer must not be
 * NULL. Failing to comply will result in the 
 * function returning an int of value 0, 
 * indicating an unsuccessfull operation.
 *
 * Frees the memory under the memory address
 * of the Node pointer.
 *
 * Returns an int of value 1 if the operation
 * was successfull, returns a 0 otherwise.
 */
int
destroy_node(SingleLinkNode* to_destroy);

/**
 * The current node and its linked node must 
 * not be NULL. Failing to comply will
 * currently not have any effects.
 * TODO: failing to free must have an effect.
 *
 * Frees the memory of the linked node.
 *
 * Should return a 1 if successfill, and a 0
 * otherwise.
 */
int
destroy_next(SingleLinkNode* to_destroy_next);

#endif /* ifndef SINGLE_LINK_NODE_H */

