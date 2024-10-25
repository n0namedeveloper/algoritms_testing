#include "lqueue.h"
#include "err.h"
#include <stdlib.h>

struct Node {
    PNode Next;
    TElem Elem;
};

struct LnkQueue {
    PNode Front;
    PNode Rear;
};

int IsEmptyQueue(LQueue Q) {
    if (Q == NULL) Error("IsEmptyQueue: incorrect queue!");
    return Q->Front == NULL;
}

LQueue CreateQueue(void) {
    LQueue Q;
    Q = malloc(sizeof(struct LnkQueue));
    if (Q == NULL) Error("CreateQueue: out of memory!");
    Q->Front = NULL;
    Q->Rear = NULL;
    return Q;
}

void RemoveQueue(LQueue *PQ) {
    if (PQ == NULL) Error("RemoveQueue: incorrect pointer!");
    if (*PQ == NULL) return;
    LQueue Q = *PQ;
    MakeEmptyQueue(Q);
    free(Q);
    *PQ = NULL;
}

void MakeEmptyQueue(LQueue Q) {
    if (Q == NULL) Error("MakeEmptyQueue: incorrect queue!");
    PNode PFirst;
    while (!IsEmptyQueue(Q)) {
        PFirst = Q->Front;
        if (Q->Front == Q->Rear) Q->Rear = NULL;  // the only element in queue
        Q->Front = Q->Front->Next;
        free(PFirst);
    }
}

void Enqueue(TElem X, LQueue Q) {
    PNode PNew;
    if (Q == NULL) Error("Enqueue: incorrect queue!");
    PNew = malloc(sizeof(struct Node));
    if (PNew == NULL) Error("Enqueue: out of memory!");
    PNew->Elem = X;
    PNew->Next = NULL;
    if (IsEmptyQueue(Q)) Q->Front = PNew;
    else Q->Rear->Next = PNew;
    Q->Rear = PNew;
}

TElem Front(LQueue Q) {
    if (Q == NULL || IsEmptyQueue(Q)) Error("Front: queue is empty or incorrect!");
    return Q->Front->Elem;
}

void Dequeue(LQueue Q) {
    if (Q == NULL || IsEmptyQueue(Q)) Error("Dequeue: queue is empty or incorrect!");
    PNode PFirst = Q->Front;
    Q->Front = Q->Front->Next;
    if (Q->Front == NULL) Q->Rear = NULL;  // если очередь была из одного элемента
    free(PFirst);
}

TElem FrontAndDequeue(LQueue Q) {
    if (Q == NULL || IsEmptyQueue(Q)) Error("FrontAndDequeue: queue is empty or incorrect!");
    TElem Elem = Front(Q);
    Dequeue(Q);
    return Elem;
}

void PrintQueue(LQueue Q) {
    if (Q == NULL) Error("PrintQueue: incorrect queue!");
    if (IsEmptyQueue(Q)) printf("Empty queue");
    else {
        PNode PTmp = Q->Front;
        while (PTmp != NULL) {
            printf("%d ", PTmp->Elem);
            PTmp = PTmp->Next;
        }
    }
}

