#ifndef ARRAYS_H
#define ARRAYS_H

#define MAX_SIZE 28
#define MAX_SIZE_LARGE 64
#include <stdbool.h>

typedef struct {
    int array[MAX_SIZE];
    int size;
} FixedArray;

typedef struct {
    int array[MAX_SIZE_LARGE];
    int size;
} FixedArrayLarge;

void initFixedArrayLarge(FixedArrayLarge *fa);
void initFixedArray(FixedArray *fa);

void addElement(FixedArray *fa, int element);
FixedArray mergeArrays(FixedArray *fa1, FixedArray *fa2);
FixedArrayLarge arrayUnion(FixedArrayLarge *fa1, FixedArrayLarge *fa2);
void printArray(FixedArray *fa);
bool isInArray(FixedArray *fa, int value);
bool isInLargeArray(FixedArrayLarge *fa, int value);

#endif