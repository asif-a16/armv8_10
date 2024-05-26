#include <stdio.h>
#include <stdlib.h>

int getArraySize(int* array) {
    int size = 0;
    while (array[size] != '\0') {
        size++;
    }
    return size;
}

void addElement(int* arr, int maxSize, int element) {
    int size = 0;

    while (arr[size] != '\0') {
        size++;
    }
    if (size < maxSize) {
        arr[size] = element;
    }
}

void printArray(int* array) {
    int size = 0;
    while (array[size] != '\0') {
        size++;
    }
    printf("Array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int* mergeArrays(int* arr1, int* arr2) {
    static int mergedArray[28];
    int size1 = 0;
    int size2 = 0;

    while (arr1[size1] != '\0') {
        size1++;
    }
    while (arr2[size2] != '\0') {
        size2++;
    }

    for (int i = 0; i < size1; i++) {
        mergedArray[i] = arr1[i];
    }

    for (int i = 0; i < size2; i++) {
        mergedArray[size1 + i] = arr2[i];
    }
    return mergedArray;
}

int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

void intersect(int *arr1, int *arr2, int *result, int *returnSize) {
    int size1 = 0;
    int size2 = 0;

    while (arr1[size1] != '\0') {
        size1++;
    }
    while (arr2[size2] != '\0') {
        size2++;
    }

    qsort(arr1, size1, sizeof(int), compare);
    qsort(arr2, size2, sizeof(int), compare);

    int i = 0, j = 0;
    *returnSize = 0;
    int temp[28];

    while (i < size1 && j < size2) {
        if (arr1[i] == arr2[j]) {
            if (*returnSize == 0 || temp[*returnSize - 1] != arr1[i]) {
                temp[*returnSize] = arr1[i];
                (*returnSize)++;
            }
            i++;
            j++;
        } else if (arr1[i] < arr2[j]) {
            i++;
        } else {
            j++;
        }
    }

    for (i = 0; i < *returnSize; i++) {
        result[i] = temp[i];
    }
}