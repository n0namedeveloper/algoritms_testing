#include <stdio.h>
#include "sort.h"

void PrintArray(int a[],int n, int prechod){
	int j;
	for( j=1; j<=n; j++)printf("%2d ",a[j]);
	printf("\n");
}

void bubbleSort(int a[], int n, int dir) {
    int i, j, temp;
    for (i = 1; i < n; i++) {
        for (j = 1; j <= n - i; j++) {
            if ((dir == ASC && a[j] > a[j + 1]) || (dir == DSC && a[j] < a[j + 1])) {
                // Swap
                temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
        printf("Pass %d: ", i);
        PrintArray(a, n, i);  // Вывод текущего состояния массива
    }
}


void insertSort(int *A, int n, int dir) {
    int i, j, value;
    for (i = 2; i <= n; i++) {
        value = A[i];
        j = i - 1;
        while (j > 0 && ((dir == ASC && A[j] > value) || (dir == DSC && A[j] < value))) {
            A[j + 1] = A[j];
            j--;
        }
        A[j + 1] = value;
        printf("Pass %d: ", i - 1);
        PrintArray(A, n, i - 1);  // Вывод текущего состояния массива
    }
}


void selectionSort(int a[], int n, int dir) {
    int i, j, minmaxIdx, temp;
    for (i = 1; i < n; i++) {
        minmaxIdx = i;
        for (j = i + 1; j <= n; j++) {
            if ((dir == ASC && a[j] < a[minmaxIdx]) || (dir == DSC && a[j] > a[minmaxIdx])) {
                minmaxIdx = j;
            }
        }
        // Swap
        temp = a[i];
        a[i] = a[minmaxIdx];
        a[minmaxIdx] = temp;
        printf("Pass %d: ", i);
        PrintArray(a, n, i);  // Вывод текущего состояния массива
    }
}

