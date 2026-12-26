#ifndef ARRA_QUEUE_H
#define ARRA_QUEUE_H

#include <la/data.h>
#include <stdlib.h>
typedef struct QueueHead QueueHead;

QueueHead*
init_array_queue(size_t size);

int
a_enqueue(QueueHead* head, Data* data);

Data*
a_dequeue(QueueHead* head);

Data*
a_queue_peel(QueueHead* head);

int
destroy_a_queue(QueueHead* victim);

#endif /* ifndef ARRA_QUEUE_H */
