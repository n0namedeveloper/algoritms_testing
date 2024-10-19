#include <stdio.h>
#include "llist.h"

int main( )
{
    LList L0, L1, L2, L3;
    int i;

    printf("\nADT List\n");

    L0 = MakeEmpty( NULL );
    L1 = MakeEmpty( NULL );
    L2 = MakeEmpty( NULL );
    L3 = MakeEmpty( NULL );

    // Тест InsertBeg
    printf("\nInsertBeg:\n");
    for( i = 0; i < 10; i++ )
    {
        InsertBeg( i, L0 );
        PrintList( L0 );
		printf("\n");
    }

    // Тест InsertEnd
    printf("\nInsertEnd:\n");
    for( i = 0; i < 10; i++ )
    {
        InsertEnd( i, L1 );
        PrintList( L1 );
		printf("\n");
    }

    // Тест Member
    printf("\nMember:\n");
    PNode P1 = Member(0,L0);
    if(IsLast(P1)) printf("last "); else printf("not last ");

    if(Member(5,L0)) printf("yes-5 "); else printf("no-5 ");
    if(Member(12,L0)) printf("yes-12 "); else printf("no-12 ");
    if(Member(3,L0)) printf("yes-3 "); else printf("no-3 ");

    // Тест Delete
    printf("\n\nDelete:\n");
    for( i = 0; i < 10; i++ )
    {
        printf("\nDelete  %d: ", i);
        Delete( i, L0 );
        PrintList( L0 );
    }
    printf("\nDelete 12: ");
    Delete(12,L0);
    PrintList( L0 );
    printf("\nDelete  0: ");
    Delete(0,L0);
    PrintList( L0 );
    printf("\nDelete  5: ");
    Delete(5,L0);
    PrintList( L0 );

    // Проверка пустоты списка
    printf("\nL0: ");
    if(IsEmpty(L0)) printf("empty "); else printf("not empty ");
    PrintList(L0);
    printf("\nL1: ");
    PrintList(L1);
    printf("\nL2: ");
    PrintList(L2);

    // Тест операции FastCat
    printf("\nTesting FastCat:\n");
    InsertEnd(10, L0);
    InsertEnd(11, L0);
    InsertEnd(12, L2);
    InsertEnd(13, L2);
    printf("L0 before FastCat: ");
    PrintList(L0);
    printf("\nL2 before FastCat: ");
    PrintList(L2);

    FastCat(L0, L2);
    printf("\nL0 after FastCat: ");
    PrintList(L0);
    printf("\nL2 after FastCat: ");
    PrintList(L2);  // L2 должен быть пуст

    // Тест операции FreshCat
    printf("\nTesting FreshCat:\n");
    L3 = FreshCat(L1, L0);
    printf("L1: ");
    PrintList(L1);
    printf("\nL0: ");
    PrintList(L0);
    printf("\nL3 (FreshCat result): ");
    PrintList(L3);

    // Тест операции Cut
    printf("\nTesting Cut:\n");
    PNode P2 = Member(5, L1);  // Ищем узел с элементом 5 в списке L1
    if (P2 != NULL) {
        L2 = Cut(L1, P2);  // Разрезаем список на два
        printf("L1 after Cut: ");
        PrintList(L1);
        printf("\nL2 after Cut: ");
        PrintList(L2);
    } else {
        printf("Node not found for Cut.\n");
    }

    // Очистка списков
    RemoveList(&L0);
    RemoveList(&L1);
    RemoveList(&L2);
    RemoveList(&L3);

    return 0;
}

