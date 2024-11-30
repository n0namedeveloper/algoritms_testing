#include <stdio.h>
#include "sort.h"

void PrintArray(int a[], int n, int prechod) {
    int j;
    for (j = 0; j < n; j++) printf("%2d ", a[j]); 
    printf("\n");
}

void bubbleSort(int a[], int n, int dir) {
    int i, j, temp;
    for (i = 1; i < n; i++) {
        for (j = n; j >= i + 1; j--) {
            int compare = (dir == ASC) ? (a[j - 1] > a[j]) : (a[j - 1] < a[j]);
            if (compare) {
                temp = a[j - 1];
                a[j - 1] = a[j];
                a[j] = temp;
            }
        }
        // Вывод состояния массива после каждого прохода
        PrintArray(a, n, 0);  // Передаем текущий проход
    }

    // Вывод массива в конце
    PrintArray(a, n, 0);  // Можно передать n или любое другое значение
}

void insertSort(int *A, int n, int dir) {
    PrintArray(A, n, 0);  // Передаем 0 или любое начальное значение для prechod

    int i, j, value;
    for (i = 2; i <= n; i++) {
        value = A[i];
        j = i - 1;
        while (j >= 1) {
            int compare = (dir == ASC) ? (A[j] > value) : (A[j] < value);
            if (compare) {
                A[j + 1] = A[j];
                j--;
            } else {
                break;
            }
        }
        A[j + 1] = value;
        // Вывод состояния массива после каждого прохода
        PrintArray(A, n, 0);  // Передаем текущий проход
    }
}

void selectionSort(int a[], int n, int dir) {
    PrintArray(a, n, 0);  // Передаем 0 или любое начальное значение для prechod

    int i, j, minidx, temp;
    for (i = 1; i < n; i++) {
        minidx = i;
        for (j = i + 1; j <= n; j++) {
            int compare = (dir == ASC) ? (a[j] < a[minidx]) : (a[j] > a[minidx]);
            if (compare) {
                minidx = j;
            }
        }
        // Swap
        temp = a[i];
        a[i] = a[minidx];
        a[minidx] = temp;
        // Вывод состояния массива после каждого прохода
        PrintArray(a, n, 0);  // Передаем текущий проход
    }
}