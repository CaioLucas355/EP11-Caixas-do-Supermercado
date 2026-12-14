
#include "queue.h"
#include <stdio.h>
#include <stdlib.h>

/* Define the queue node and queue structures. */

struct queue_node {
    int senha;
    QueueNode *next;
};

struct queue {
    int size;
    QueueNode *head;
    QueueNode *tail;
};

// Returns a new empty queue.
// Cost: O(1).
Queue *q_create(void) {
    Queue *newQueue = malloc(sizeof(Queue));

    if (newQueue == NULL) {
        return NULL;
    }

    newQueue->size = 0;
    newQueue->head = NULL;
    newQueue->tail = NULL;

    return newQueue;
}

// Inserts x at the end of q.
// Cost: O(1).
void q_enqueue(Queue *q, int x) {
    QueueNode *newNode = malloc(sizeof(QueueNode));

    if (newNode == NULL) {
        return;
    }

    newNode->senha = x;
    newNode->next = NULL;

    if (q->tail == NULL) {
        q->head = newNode;
    } else {
        q->tail->next = newNode;
    }

    q->tail = newNode;
    q->size++;
}

// Removes the first element of q and returns it.
// Requires: q is not empty.
// Cost: O(1).
int q_dequeue(Queue *q) {
    QueueNode *p = q->head;
    int value = p->senha;

    q->head = p->next;

    if (q->head == NULL) {
        q->tail = NULL;
    }

    free(p);
    q->size--;

    return value;
}

// Returns the number of elements of q.
// Cost: O(1).
int q_size(Queue *q) {
    return q->size;
}

// Frees q.
// Cost: O(n).
void q_free(Queue *q) {
    if (q == NULL) {
        return;
    }
    
    QueueNode *p = q->head;

    while (p != NULL) {
        QueueNode *next = p->next;
        free(p);
        p = next;
    }

    free(q);
}

void q_print(Queue *q) {
    QueueNode *aux = q->head;

    while (aux != NULL) {
        printf("%d ", aux->senha);
        aux = aux->next;
    }
}