#include <stdio.h>
#include "lqueue.h"

void RadixSort(char* A[],int n,int k){
     char* B[10][n];
     int pocB[10];
     int x,y;
     int i,j;
     for(i=0;i<10;i++)pocB[i]=0;
     for(j=k-1;j>=0;j--){
          for(i=0;i<n;i++){
             x=A[i][j]-'0';
             B[x][pocB[x]++]=A[i];
             }
          for(y=0,x=0;x<10;x++){
              for(i=0;i<pocB[x];i++)
                  A[y++]=B[x][i];
              pocB[x]=0;
              }
     }
}

void RadixSortQueue(char* A[], int n, int k) {
    int digit, pass;
    LQueue buckets[10];
    TElem temp;

    // Создание массивов очередей (buckets)
    for (int i = 0; i < 10; i++) {
        buckets[i] = CreateQueue();
    }

    // Выполняем k проходов (по разрядам)
    for (pass = k - 1; pass >= 0; pass--) {
        // Распределяем элементы по buckets в зависимости от текущего разряда
        for (int i = 0; i < n; i++) {
            digit = A[i][pass] - '0';  // Получение значения текущего разряда
            Enqueue(A[i], buckets[digit]);
        }

        // Извлекаем элементы из buckets и обновляем массив
        int index = 0;
        for (int i = 0; i < 10; i++) {
            while (!IsEmptyQueue(buckets[i])) {
                A[index++] = FrontAndDequeue(buckets[i]);
            }
        }

        // Вывод массива после текущего прохода в требуемом формате

        for (int i = 0; i < n; i++) {
            printf("%s ", A[i]);
        }
        printf("\n");
    }

    // Освобождение памяти для buckets
    for (int i = 0; i < 10; i++) {
        RemoveQueue(&buckets[i]);
    }
}
