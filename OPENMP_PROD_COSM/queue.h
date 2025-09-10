#ifndef QUEUE_H
#define QUEUE_H

#include <stdlib.h>

typedef struct {

    void* head;
    void* tail;

    size_t size;

} queue_t;

typedef struct {

    void* data;
    void* next;

    size_t size;

} node_t;

/**
 * @brief initializes a queue
 * 
 * @param q the queue
 */
void q_init_queue(queue_t* q){

    q->head = NULL;
    q->tail = NULL;
    q->size = 0;

}

/**
 * @brief initilizes a node
 * 
 * @param n the node
 */
void q_init_node(node_t* n){

    n->data = NULL;
    n->next = NULL;
    n->size = 0;

}

/**
 * @brief pushes a node into the queue. Note: node must be allocated on a heap
 * 
 * @param q the queue
 * @param n the node
 */
void q_enqueue(queue_t* q, node_t* node){

    if(q->size == 0){
        q->head = node;
    } else {
        ((node_t*)q->tail)->next = node;
    }

    q->tail = node;
    node->next = NULL;

    q->size += 1;

}

/**
 * @brief pops a node from the queue
 * 
 * @param q the queue
 * @return node_t* the pointer to the node on the heap
 */
node_t* q_dequeue(queue_t* q){

    if(q->size == 0){
        return NULL;   
    }

    node_t* popped = q->head;

    if(q->size == 1){
        q->tail = NULL;
    } 
    
    q->head = popped->next;
    q->size -= 1;

    return popped;

}

#endif