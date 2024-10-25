#include <stdio.h>
#include "lstack.h"

int main() {
    LStack S0, S1;

    S0 = CreateStack();
    S1 = CreateStack();

    printf("\nADT Stack\n");

    // Push operation
    printf("\nPush: ");
    for (int i = 1; i <= 5; i++) {
        Push(i, S0);
        Push(i, S1);
        printf("%d ", i);
    }

    // PrintStack operation
    printf("\nPrintStack: ");
    printf("\nS0: ");
    PrintStack(S0);
    printf("\nS1: ");
    PrintStack(S1);

    // Testing Top and Pop operations
    printf("\nTop: %d", Top(S0));  // Top should return 5
    Pop(S0);                       // Pop removes 5
    printf("\nTop after Pop: %d", Top(S0));  // Top should now return 4

    // Testing TopAndPop operation
    printf("\nTopAndPop: %d", TopAndPop(S0));  // TopAndPop should return 4 and remove it
    printf("\nTop after TopAndPop: %d", Top(S0));  // Top should now return 3

    // MakeEmpty operation for S1
    printf("\nMakeEmpty: [MakeEmptyStack(S1)]");
    MakeEmptyStack(S1);

    // Check if stacks are empty
    printf("\nIsEmpty: ");
    if (IsEmptyStack(S0))
        printf("S0 empty ");
    else
        printf("S0 not empty ");
    if (IsEmptyStack(S1))
        printf("S1 empty ");
    else
        printf("S1 not empty ");

    // Remove stacks
    RemoveStack(&S0);
    RemoveStack(&S1);
    printf("\n");

    return 0;
}
