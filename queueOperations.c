#include <stdlib.h>
#include "queueOperations.h"

node* creatingQueue(void) {
    node* q = malloc(sizeof(node));
    q->prev = NULL;
    q->currLevel = NULL;
    q->next = NULL;
    return q;
}

node* enQueue(node *tail, int *arr, int arrSize) {
    // Выделяем память лоя иекущего "уровня"
    node *newNode = malloc(sizeof(node));
    newNode->currLevel = malloc(sizeof(level));

    // Выделяем память для уровня + заполняем
    newNode->currLevel->array = malloc(arrSize * sizeof(int));
    for (int i = 0; i < arrSize; i++) {
        newNode->currLevel->array[i] = arr[i];
    }

    newNode->currLevel->size = arrSize;

    if (tail->currLevel != NULL) {
        newNode->prev = tail;
        newNode->next = NULL;
        tail->next = newNode;
    }

    return newNode;
}

void levelBack(node** q) {
    if (q && *q && (*q)->prev) {
        *q = (*q)->prev;
    }
}

void backToStart(node** q) {
    while ((*q)->prev != NULL) {
        levelBack(q);
    }
}

void toTail(node** q) {
    while ((*q)->next != NULL) {
        *q = (*q)->next;
    }
}

void freeQueue(node* q) {
    backToStart(&q);
    node *temp;
    while (q != NULL) {
        temp = q;
        q = q->next;

        free(temp->currLevel->array);
        free(temp->currLevel);
        free(temp);
    }
}
