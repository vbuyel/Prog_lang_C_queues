#ifndef QUEUEOPERATIONS_H
#define QUEUEOPERATIONS_H

typedef struct {
    int size;
    int* array;
} level;

typedef struct node {
    struct node* prev;
    level* currLevel;
    struct node* next;
} node;

node* creatingQueue(void);
node* enQueue(node* tail, int* arr, int arrSize);
void levelBack(node** q);
void backToStart(node** q);
void toTail(node** q);
void freeQueue(node* q);

#endif
