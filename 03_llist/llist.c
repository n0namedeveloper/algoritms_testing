#include "llist.h"
#include "err.h"
#include <stdlib.h>

struct Node
{
    PNode Next;
    TElem Elem;
};

struct LnkList
{
    PNode First;
    PNode Last;
};

// Создаёт пустой список
LList MakeEmpty(LList L)
{
    LList PL;
    if (L != NULL) 
        RemoveList(&L);
    PL = malloc(sizeof(struct LnkList));
    if (PL == NULL) 
        Error("MakeEmpty: out of memory!");
    PL->First = NULL;
    PL->Last = NULL;
    return PL;
}

// Удаляет непустой список
void RemoveList(LList *PL)
{
    if (PL == NULL || *PL == NULL) 
        Error("RemoveList: incorrect pointer or empty list!");
    
    PNode T, P;
    LList L = *PL;
    P = L->First;
    while (P != NULL) {
        T = P->Next;
        free(P);
        P = T;
    }
    free(L);
    *PL = NULL;
}

// Удаляет элемент X из списка L
void Delete(TElem X, LList L)
{
    if (L == NULL) 
        Error("Delete: list is NULL!");

    if (Member(X, L)) {
        PNode P = L->First;
        PNode C = L->First;
        while (C != NULL) {
            if (C->Elem == X) {
                if (C->Next == NULL) 
                    L->Last = P;  // последний элемент списка
                if (C->Next == NULL && P == C) 
                    L->Last = NULL;  // единственный элемент списка
                if (P == C) 
                    L->First = C->Next;  // первый элемент списка
                else 
                    P->Next = C->Next;
                free(C);
                break;
            }
            P = C;
            C = C->Next;
        }
    }
}

// Проверяет, пуст ли список
int IsEmpty(LList L)
{
    if (L == NULL) 
        Error("IsEmpty: list is NULL!");
    return L->First == NULL;
}

// Проверяет, является ли P последним узлом в списке
int IsLast(PNode P)
{
    if (P == NULL) 
        Error("IsLast: node is NULL!");
    return P->Next == NULL;
}

// Возвращает указатель на узел с элементом X, если он есть в списке
PNode Member(TElem X, LList L)
{
    if (L == NULL) 
        Error("Member: list is NULL!");

    PNode P = L->First;
    while (P != NULL) {
        if (P->Elem == X) 
            return P;
        P = P->Next;
    }
    return NULL;
}

// Вставляет элемент X в начало списка L
void InsertBeg(TElem X, LList L)
{
    if (L == NULL) 
        Error("InsertBeg: list is NULL!");

    PNode T = malloc(sizeof(struct Node));
    if (T == NULL) 
        Error("InsertBeg: out of memory!");
    
    T->Elem = X;
    T->Next = L->First;
    if (IsEmpty(L)) 
        L->Last = T;
    L->First = T;
}

// Вставляет элемент X в конец списка L
void InsertEnd(TElem X, LList L)
{
    if (L == NULL) 
        Error("InsertEnd: list is NULL!");

    PNode T = malloc(sizeof(struct Node));
    if (T == NULL) 
        Error("InsertEnd: out of memory!");

    T->Elem = X;
    T->Next = NULL;
    if (IsEmpty(L)) {
        L->First = T;
        L->Last = T;
    } else {
        L->Last->Next = T;
        L->Last = T;
    }
}

// Возвращает указатель на первый узел списка L
PNode First(LList L)
{
    if (L == NULL) 
        Error("First: list is NULL!");
    return L->First;
}

// Возвращает указатель на следующий узел
PNode Next(PNode P)
{
    if (P == NULL) 
        Error("Next: node is NULL!");
    return P->Next;
}

// Возвращает указатель на структуру LList
LList Head(LList L)
{
    return L;
}

// Возвращает элемент из узла P
TElem Get(PNode P)
{
    if (P == NULL) 
        Error("Get: node is NULL!");
    return P->Elem;
}

// Печатает элементы списка L
void PrintList(LList L)
{
    if (L == NULL) {
        printf("PrintList: list is NULL!\n");
        return;
    }

    PNode P = First(L);
    if (IsEmpty(L)) 
        printf("Empty list");
    else {
        while (P != NULL) {
            printf("%d ", Get(P));
            P = Next(P);
        }
    }
}
