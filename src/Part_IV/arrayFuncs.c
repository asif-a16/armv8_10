#include <stdio.h>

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