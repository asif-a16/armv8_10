#include <stdio.h>
#include <stdlib.h>
#include "arrays.h"
#include <stdbool.h>

bool isInArray(FixedArray *fa, int value) {
    for (int i = 0; i < fa->size; i++) {
        if (fa->array[i] == value) {
            return true;
        }
    }
    return false;
}

bool isInLargeArray(FixedArrayLarge *fa, int value) {
    for (int i = 0; i < fa->size; i++) {
        if (fa->array[i] == value) {
            return true;
        }
    }
    return false;
}

void initFixedArray(FixedArray *fa) {
    fa->size = 0;
}

void initFixedArrayLarge(FixedArrayLarge *fa) {
    fa->size = 0;
}

void initFixedArraySmall(FixedArraySmall *fa){
    fa->size = 0;
}

void initFixedArrayMedium(FixedArrayMedium *fa){
    fa->size = 0;
}

void addElementSmall(FixedArraySmall *fa, int element){
    fa->array[fa->size] = element;
    fa->size++;
}

void addElement(FixedArray *fa, int element) {
    fa->array[fa->size] = element;
    fa->size++;
}

void addElementLarge(FixedArrayLarge *fa, int element) {
    fa->array[fa->size] = element;
    fa->size++;
}

// void printValidMoves(FixedArray fa) {
//     printf("Valid moves: ");
//     for (int i = 0; i < fa.size; i++) {
//         printf("%c", (fa.array[i]%8) + 'a');
//         printf("%d ", fa.array[i]/8 + 1);
//     }
//     printf("\n");
// }

// void printArraySmall(FixedArraySmall *fa){
//     printf("Array: ");
//     for (int i = 0; i < fa->size; i++){
//         printf("%d ",fa->array[i]);
//     }
//     printf("\n");
// }

// void printArray(FixedArray *fa){
//     printf("Array: ");
//     for (int i = 0; i < fa->size; i++){
//         printf("%d ",fa->array[i]);
//     }
//     printf("\n");
// }

// void printArrayLarge(FixedArrayLarge *fa){
//     printf("Array: ");
//     for (int i = 0; i < fa->size; i++){
//         printf("%d ",fa->array[i]);
//     }
//     printf("\n");
// }


void mergeArrays(FixedArray *fa1, FixedArray *fa2) {
    for (int i = 0; i < fa2->size; i++) {
        addElement(fa1, fa2->array[i]);
    }
}

void cast(FixedArray *fa1, FixedArraySmall *fa2){
    for (int i = 0; i < fa2->size; i++){
        addElement(fa1,fa2->array[i]);
    }
}


void unionLarge(FixedArrayLarge *fa1, FixedArray *fa2){
    for (int i = 0; i < fa2->size; i++){
        if(!isInLargeArray(fa1,fa2->array[i])) {
            addElementLarge(fa1,fa2->array[i]);
        }
    }
}

void mergeSmall(FixedArraySmall *fa1, FixedArraySmall *fa2) {
    for (int i = 0; i < fa2->size; i++){
        addElementSmall(fa1,fa2->array[i]);
    }
}

void mergeEndpoints(FixedArrayLarge *fa1, FixedArraySmall *fa2){
    for(int i = 0; i < fa2->size; i++){
        addElementLarge(fa1,fa2->array[i]);
    }
}

/*int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

void intersect(int *arr1, int size1, int *arr2, int size2, int *result, int *returnSize) {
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
}*/

FixedArray differenceArrays(FixedArray *fa1, FixedArray *fa2) {
    FixedArray result;
    initFixedArray(&result);

    for (int i = 0; i < fa1->size; i++) {
        if (!isInArray(fa2, fa1->array[i])) {
            addElement(&result, fa1->array[i]);
        }
    }

    return result;
}