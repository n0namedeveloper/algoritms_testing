#include <stdio.h>
#include "lqueue.h"

int main() {
    printf("\nADT Queue\n");

    LQueue Q1, Q2;
    Q1 = CreateQueue();
    Q2 = CreateQueue();

    // Проверка операции Dequeue на пустой очереди
    printf("\nDequeue: ");
    if (IsEmptyQueue(Q1))
        printf("empty queue");

    // Добавляем элементы в очередь Q1
    printf("\nEnqueue: ");
    for (int i = 1; i <= 5; i++) {
        Enqueue(i, Q1);
        printf("Enqueue %d ", i);
    }

    // Вывод Front для Q1
    printf("\nFront: [Front(Q1)]\n");
    printf("%d ", Front(Q1));
    printf("%d ", Front(Q1));
    printf("%d", Front(Q1));

    // Проверяем операцию FrontAndDequeue на Q1
    printf("\nFrontAndDequeue: [FrontAndDequeue(Q1)]\n");
    printf("%d ", FrontAndDequeue(Q1));  // Удаление первого элемента
    PrintQueue(Q1); // Вывод оставшихся элементов

    // Проверяем состояние Q1
    if (IsEmptyQueue(Q1)) printf("\nQ1 empty ");
    else printf("\nQ1 not empty %d", Front(Q1));

    // Очищаем Q1 полностью
    MakeEmptyQueue(Q1);
    if (IsEmptyQueue(Q1)) printf("\nQ1 empty");
    else printf("\nQ1 not empty");

    // Добавляем элементы в Q2 для тестирования MakeEmptyQueue
    printf("\nMakeEmptyQueue:\n");
    for (int i = 1; i <= 5; i++) {
        Enqueue(i, Q2);
        printf("%d ", i);
    }

    // Проверяем состояние Q2 до и после очистки
    if (IsEmptyQueue(Q2)) printf("Q2 empty ");
    else printf("Q2 not empty ");
    PrintQueue(Q2);

    MakeEmptyQueue(Q2);
    if (IsEmptyQueue(Q2)) printf("Q2 empty ");
    else printf("Q2 not empty ");
    PrintQueue(Q2);

    // Удаление обеих очередей
    RemoveQueue(&Q1);
    RemoveQueue(&Q2);
    printf("\n");

    return 0;
}
