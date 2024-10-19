#include "llist.h"
#include "err.h"
#include <stdlib.h>

struct Node {
    PNode Next;
    TElem Elem;
};

struct LnkList {
    PNode First;
    PNode Last;
};

// Создание пустого списка
LList MakeEmpty(LList L) {
    LList PL;
    if (L != NULL) RemoveList(&L);
    PL = malloc(sizeof(struct LnkList));
    if (PL == NULL) Error("MakeEmpty: out of memory!");
    PL->First = NULL;
    PL->Last = NULL;
    return PL;
}

// Удаление непустого списка
void RemoveList(LList *PL) {
    if (PL == NULL || *PL == NULL) return;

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

// Удаление элемента X из списка L
void Delete(TElem X, LList L) {
    if (L == NULL) Error("Delete: incorrect list!");

    PNode P, C;
    if (Member(X, L)) {
        P = L->First;
        C = L->First;
        while (C != NULL) {
            if (C->Elem == X) {
                if (C->Next == NULL) L->Last = P; // последний элемент списка
                if (C->Next == NULL && P == C) L->Last = NULL; // единственный элемент списка
                if (P == C) L->First = C->Next; // первый элемент списка
                else P->Next = C->Next;
                free(C);
                break;
            }
            P = C;
            C = C->Next;
        }
    }
}

// Проверка, пуст ли список
int IsEmpty(LList L) {
    if (L == NULL) Error("IsEmpty: incorrect list!");
    return L->First == NULL;
}

// Проверка, является ли P последней позицией в списке
int IsLast(PNode P) {
    if (P == NULL) Error("IsLast: incorrect pointer!");
    return P->Next == NULL;
}

// Поиск элемента X в списке L, возвращает NULL, если не найден
PNode Member(TElem X, LList L) {
    if (L == NULL) return NULL;

    PNode P = L->First;
    while (P != NULL) {
        if (P->Elem == X) break;
        P = P->Next;
    }
    return P;
}

// Вставка элемента X в начало списка L
void InsertBeg(TElem X, LList L) {
    if (L == NULL) Error("InsertBeg: incorrect list!");

    PNode T = malloc(sizeof(struct Node));
    if (T == NULL) Error("InsertBeg: out of memory!");
    T->Elem = X;
    T->Next = L->First;

    if (IsEmpty(L)) L->Last = T;
    L->First = T;
}

// Вставка элемента X в конец списка L
void InsertEnd(TElem X, LList L) {
    if (L == NULL) Error("InsertEnd: incorrect list!");

    PNode T = malloc(sizeof(struct Node));
    if (T == NULL) Error("InsertEnd: out of memory!");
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

// Возвращает указатель на первый элемент списка
PNode First(LList L) {
    if (L == NULL) Error("First: incorrect list!");
    return L->First;
}

// Возвращает указатель на следующий элемент
PNode Next(PNode P) {
    if (P == NULL) Error("Next: incorrect pointer!");
    return P->Next;
}

// Возвращает указатель на структуру LList
LList Head(LList L) {
    return L;
}

// Возвращает элемент на указанной позиции
TElem Get(PNode P) {
    if (P == NULL) Error("Get: incorrect pointer!");
    return P->Elem;
}

// Вывод элементов списка
void PrintList(LList L) {
    if (L == NULL) {
        printf("PrintList: incorrect list!\n");
        return;
    }

    PNode P = First(L);
    if (IsEmpty(L)) printf("Empty list");
    else {
        while (P != NULL) {
            printf("%d ", Get(P));
            P = Next(P);
        }
    }
}

// Операция FastCat с проверкой на NULL
LList FastCat(LList L1, LList L2) {
    if (L1 == NULL || L2 == NULL) {
        Error("FastCat: one or both lists are NULL!");
        return NULL;
    }

    if (IsEmpty(L1)) {
        return L2;
    }

    if (IsEmpty(L2)) {
        return L1;
    }

    L1->Last->Next = L2->First;
    L1->Last = L2->Last;

    L2->First = NULL;
    L2->Last = NULL;

    return L1;
}

// Операция FreshCat (создание нового списка)
LList FreshCat(LList L1, LList L2) {
    if (L1 == NULL || L2 == NULL) {
        Error("FreshCat: one or both lists are NULL!");
        return NULL;
    }

    LList L3 = MakeEmpty(NULL);
    PNode P;

    P = First(L1);
    while (P != NULL) {
        InsertEnd(Get(P), L3);
        P = Next(P);
    }

    P = First(L2);
    while (P != NULL) {
        InsertEnd(Get(P), L3);
        P = Next(P);
    }

    return L3;
}

// Операция Cut с проверкой на NULL
LList Cut(LList L, PNode P) {
    if (L == NULL || P == NULL) {
        Error("Cut: list or node is NULL!");
        return NULL;
    }

    LList L2 = MakeEmpty(NULL);
    PNode Curr = L->First;
    PNode Prev = NULL;

    while (Curr != NULL && Curr != P) {
        Prev = Curr;
        Curr = Curr->Next;
    }

    if (Curr == NULL) return L2;

    if (Prev != NULL) {
        Prev->Next = NULL;
        L->Last = Prev;
    } else {
        L->First = NULL;
        L->Last = NULL;
    }

    L2->First = Curr;
    L2->Last = L->Last;

    return L2;
}
