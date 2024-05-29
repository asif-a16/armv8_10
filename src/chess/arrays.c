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

bool isInMassiveArray(FixedArrayMassive *fa, int value) {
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

void initFixedArrayMassive(FixedArrayMassive *fa) {
    fa->size = 0;
}

void addElement(FixedArray *fa, int element) {
    if (fa->size < MAX_SIZE) {
        fa->array[fa->size] = element;
        fa->size++;
    }
}

void addElementMassive(FixedArrayMassive *fa, int element) {
    if (fa->size < MAX_MOVES) {
        fa->array[fa->size] = element;
        fa->size++;
    }
}

void printArray(FixedArray fa) {
    printf("Array: ");
    for (int i = 0; i < fa.size; i++) {
        printf("%c", (fa.array[i]%8) + 'a');
        printf("%d ", fa.array[i]/8 + 1);
    }
    printf("\n");
}

void printArrayMassive(FixedArrayMassive fa) {
    printf("Array: ");
    for (int i = 0; i < fa.size; i++) {
        printf("%c", (fa.array[i]%8) + 'a');
        printf("%d ", fa.array[i]/8 + 1);
    }
    printf("\n");
}

FixedArray mergeArrays(FixedArray *fa1, FixedArray *fa2) {
    FixedArray mergedArray;
    initFixedArray(&mergedArray);

    for (int i = 0; i < fa1->size; i++) {
        addElement(&mergedArray, fa1->array[i]);
    }

    for (int i = 0; i < fa2->size; i++) {
        addElement(&mergedArray, fa2->array[i]);
    }
    mergedArray.size = fa1->size + fa2->size;
    return mergedArray; // will return actual structure
}

FixedArrayMassive mergeArraysMassive(FixedArrayMassive *fa1, FixedArray *fa2) {
    FixedArrayMassive mergedArray;
    initFixedArrayMassive(&mergedArray);

    for (int i = 0; i < fa1->size; i++) {
        addElementMassive(&mergedArray, fa1->array[i]);
    }

    for (int i = 0; i < fa2->size; i++) {
        addElementMassive(&mergedArray, fa2->array[i]);
    }
    mergedArray.size = fa1->size + fa2->size;
    return mergedArray; // will return actual structure
}

FixedArrayLarge arrayUnion(FixedArrayLarge *fa1, FixedArray *fa2) {
    FixedArrayLarge result;
    initFixedArrayLarge (&result);

    for (int i = 0; i < fa1->size; i++) {
        if (!isInLargeArray(&result, fa1->array[i])) {
            result.array[result.size++] = fa1->array[i];
        }
    }

    for (int i = 0; i < fa2->size; i++) {
        if (!isInLargeArray(&result, fa2->array[i])) {
            result.array[result.size++] = fa2->array[i];
        }
    }

    return result;
}

FixedArrayMassive arrayUnionMassive(FixedArrayMassive *fa1, FixedArray *fa2) {
    FixedArrayMassive result;
    initFixedArrayMassive (&result);

    for (int i = 0; i < fa1->size; i++) {
        if (!isInMassiveArray(&result, fa1->array[i])) {
            addElementMassive(&result,fa1->array[i]);
        }
    }

    for (int i = 0; i < fa2->size; i++) {
        if (!isInMassiveArray(&result, fa2->array[i])) {
            addElementMassive(&result,fa2->array[i]);
        }
    }

    return result;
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