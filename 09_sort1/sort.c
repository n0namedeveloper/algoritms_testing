#include <stdio.h>

#define ASC 1  // Константа для восходящей сортировки
#define DSC 0  // Константа для нисходящей сортировки

// Функция для вывода массива
void PrintArray(int A[], int n) {
    for (int i = 1; i <= n; i++) {  // Изменено, чтобы включать последний элемент
        printf("%d ", A[i]);
    }
    printf("\n");
}

// BubbleSort с пропуском нулей
void bubbleSort(int A[], int n, int dir) {
    for (int i = 1; i <= n - 1; i++) {  // Изменено для индексации от 1
        for (int j = n; j > i; j--) {
            if (A[j] != 0 && A[j - 1] != 0) {  // Пропускаем нули
                if ((dir == ASC && A[j - 1] > A[j]) || (dir == DSC && A[j - 1] < A[j])) {
                    int temp = A[j];
                    A[j] = A[j - 1];
                    A[j - 1] = temp;
                }
            }
        }
        PrintArray(A, n);  // Печать массива после каждой итерации
    }
}

// InsertionSort с пропуском нулей
void insertSort(int A[], int n, int dir) {
    for (int i = 2; i <= n; i++) {  // Начинаем с индекса 2
        if (A[i] == 0) continue;  // Пропускаем нули
        int value = A[i];
        int j = i - 1;
        while (j >= 1 && A[j] != 0 && ((dir == ASC && A[j] > value) || (dir == DSC && A[j] < value))) {
            A[j + 1] = A[j];
            j--;
        }
        A[j + 1] = value;
        PrintArray(A, n);  // Печать массива после каждой итерации
    }
}

// SelectionSort с пропуском нулей
void selectionSort(int A[], int n, int dir) {
    for (int i = 1; i <= n - 1; i++) {
        if (A[i] == 0) continue;  // Пропускаем нули
        int minmaxIdx = i;
        for (int j = i + 1; j <= n; j++) {
            if (A[j] != 0 && ((dir == ASC && A[j] < A[minmaxIdx]) || (dir == DSC && A[j] > A[minmaxIdx]))) {
                minmaxIdx = j;
            }
        }
        // Обмен элементов
        if (minmaxIdx != i && A[minmaxIdx] != 0) {
            int temp = A[i];
            A[i] = A[minmaxIdx];
            A[minmaxIdx] = temp;
        }
        PrintArray(A, n);  // Печать массива после каждой итерации
    }
}
