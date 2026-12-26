#ifndef QUEUE_H
#define QUEUE_H

#include <la/single_link_node.h>
#include <la/data.h>

typedef struct Queue Queue;

Queue*
init_queue(Data* val);

int
enqueue(Queue* queue, SingleLinkNode* enqueued_node);

SingleLinkNode*
dequeue(Queue* queue);

Data*
queue_peek(Queue* queue);

int
destroy_queue(Queue* queue);

#endif /* ifndef QUEUE_H */

