#include "arrays.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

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

void initCircularArray(CircularArray *ca) {
    ca->head = 0;
    for (int i = 0; i < CIRCULAR_ARRAY_SIZE; i++) {
        ca->array[i][0] = '\0';
    }
}

void initFixedArray(FixedArray *fa) {
  fa->size = 0;
}

void fullyClearFixedArray(FixedArray *fa) {
  for (int i = 0; i < fa->size; i++) {
    fa->array[i] = 0;
  }
  fa->size = 0;
}

void initFixedArrayLarge(FixedArrayLarge *fa) {
  fa->size = 0;
}

void initFixedArraySmall(FixedArraySmall *fa) {
  fa->size = 0;
}

void initFixedArrayMedium(FixedArrayMedium *fa) {
  fa->size = 0;
}

void addElementSmall(FixedArraySmall *fa, int element) {
  fa->array[fa->size] = element;
  fa->size++;
}

void addElementCircular(CircularArray* ca, char* str) {
    my_strncpy(ca->array[ca->head], str, NOTATION_LENGTH - 1);
    ca->array[ca->head][NOTATION_LENGTH - 1] = '\0';
    ca->head = (ca->head + 1) % CIRCULAR_ARRAY_SIZE;
}

void addElement(FixedArray *fa, int element) {
  fa->array[fa->size] = element;
  fa->size++;
}

void addElementLarge(FixedArrayLarge *fa, int element) {
  fa->array[fa->size] = element;
  fa->size++;
}

void mergeArrays(FixedArray *fa1, FixedArray *fa2) {
  for (int i = 0; i < fa2->size; i++) {
    addElement(fa1, fa2->array[i]);
  }
}

void cast(FixedArray *fa1, FixedArraySmall *fa2) {
  for (int i = 0; i < fa2->size; i++) {
    addElement(fa1, fa2->array[i]);
  }
}

void unionLarge(FixedArrayLarge *fa1, FixedArray *fa2) {
  for (int i = 0; i < fa2->size; i++) {
    if (!isInLargeArray(fa1, fa2->array[i])) {
      addElementLarge(fa1, fa2->array[i]);
    }
  }
}

void mergeSmall(FixedArraySmall *fa1, FixedArraySmall *fa2) {
  for (int i = 0; i < fa2->size; i++) {
    addElementSmall(fa1, fa2->array[i]);
  }
}

void mergeEndpoints(FixedArrayLarge *fa1, FixedArraySmall *fa2) {
  for (int i = 0; i < fa2->size; i++) {
    addElementLarge(fa1, fa2->array[i]);
  }
}

void symmetricDifference(FixedArray *res, FixedArray *a, FixedArray *b) {
  initFixedArray(res);
  for (int i = 0; i < a->size; i++) {
    if (!isInArray(b, a->array[i])) {
      addElement(res, a->array[i]);
    }
  }
  for (int i = 0; i < b->size; i++) {
    if (!isInArray(a, b->array[i])) {
      addElement(res, b->array[i]);
    }
  }
}

void copyArray(FixedArray *dest, FixedArray *src) {
  initFixedArray(dest);
  for (int i = 0; i < src->size; i++) {
    addElement(dest, src->array[i]);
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