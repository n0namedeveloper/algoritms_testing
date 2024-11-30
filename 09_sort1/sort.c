#include <stdio.h>
#include "sort.h"

void PrintArray(int a[], int n) {
    for (int j = 0; j < n; j++) {  // Начинаем с индекса 0
        printf("%2d ", a[j]);
    }
    printf("\n");
}

void bubbleSort(int a[], int n, int dir) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {  // Начинаем с индекса 0
        for (j = 0; j < n - i - 1; j++) {  // Уменьшаем диапазон
            if ((dir == ASC && a[j] > a[j + 1]) || (dir == DSC && a[j] < a[j + 1])) {
                // Swap
                temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
        PrintArray(a, n);  // Печать текущего состояния массива
    }
}

void insertSort(int *A, int n, int dir) {
    int i, j, value;
    for (i = 1; i < n; i++) {  // Начинаем с индекса 1
        value = A[i];
        j = i - 1;
        while (j >= 0 && ((dir == ASC && A[j] > value) || (dir == DSC && A[j] < value))) {
            A[j + 1] = A[j];
            j--;
        }
        A[j + 1] = value;
        PrintArray(A, n);  // Печать текущего состояния массива
    }
}

void selectionSort(int a[], int n, int dir) {
    int i, j, minmaxIdx, temp;
    for (i = 0; i < n - 1; i++) {  // Начинаем с индекса 0
        minmaxIdx = i;
        for (j = i + 1; j < n; j++) {  // Уменьшаем диапазон
            if ((dir == ASC && a[j] < a[minmaxIdx]) || (dir == DSC && a[j] > a[minmaxIdx])) {
                minmaxIdx = j;
            }
        }
        // Swap
        temp = a[i];
        a[i] = a[minmaxIdx];
        a[minmaxIdx] = temp;
        PrintArray(a, n);  // Печать текущего состояния массива
    }
}
