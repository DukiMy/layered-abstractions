/*
 * stack.h 
 *
 * Author: Durim Mizieraj.
 *
 * The functions are documented according to 
 * the postulates of the Hoare triple, wherever
 * it is applicable.
 */

#ifndef STACK_H
#define STACK_H

#include <la/data.h>
#include <la/single_link_node.h>
#include <stdlib.h>

typedef struct Stack Stack;

/**
 * The system must be have memory to the size 
 * of one stack that it can allocate.
 * Failing to comply will result in a ENOMEM 
 * error.
 *
 * Allocates memory for one nullified stack with
 * a size variable initiated with the value 0.
 */
Stack*
init_stack(void);

/**
 * The Stack pointer must be initiated by the fu-
 * nction 'Stack* init_stack(void)' and the Node 
 * has to be initiated by the function
 * 'Node* init_node(void)'.
 * Failing to do so will result in an ENOMEM 
 * error that gets logged to stderr.
 *
 * The provided node will get its next pointer
 * assigned to the stacks top node, and the 
 * stacks top pointer will get assigned to the
 * provided node. A counter containing the amount
 * of nodes in the stack will get incremented.
 *
 * The result of the operation is represented 
 * by an integer.
 *   1 → true
 *   0 → false
 */
int
push(Stack* to_push, SingleLinkNode* node);

/**
 * The Stack pointer must be initiated by the fu-
 * nction 'Stack* init_stack(void)' and it has to
 * be of size > 0. Failing to comply with the 
 * precondition will result in an ENODATA logged
 * to stderr.
 *
 * Removes a node from the stack. and sets its
 * next node at the top of the stack.
 *
 * Returns a singly linked node where the pointer
 * to the next node has been nullified.
 */
SingleLinkNode*
pop(Stack* to_pop);

/**
 * The Stack pointer must be initiated by the fu-
 * nction 'Stack* init_stack(void)'
 *
 * Returns the data held by the node at the top 
 * of the stack.
 *
 * NOTE:
 * Datastruct needs a method for returning a 
 * typed value. As of now, the stack knows of 
 * data, which although acceptable, is not 
 * satisfactory for my standards.
 */
Data*
stack_peek(Stack* to_peek);

/**
 * The Stack pointer must be initiated by the fu-
 * nction 'Stack* init_stack(void)'
 *
 * Expect an integer representing the amount of 
 * nodes in the stack.
 */
size_t
get_size(Stack* to_measure);

/**
 * The Stack pointer must be initiated by the fu-
 * nction 'Stack* init_stack(void)'
 *
 * Frees up the memory that was allocated to this
 * stack and its nodes.
 * 
 * All structured data held by the stack will be
 * destroyed.
 */
int
destroy_stack(Stack* to_destroy);

#endif /* ifndef STACK_H */

