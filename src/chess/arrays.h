#ifndef ARRAYS_H
#define ARRAYS_H

#define MAX_SIZE 28
#define FULL_BOARD_SIZE 64
#include <stdbool.h>

typedef struct {
    int array[MAX_SIZE];
    int size;
} FixedArray;

typedef struct {
    int array[FULL_BOARD_SIZE];
    int size;
} FixedArrayLarge;

typedef struct {
    FixedArray array[FULL_BOARD_SIZE];
    int size;
} FixedArrayMassive;


void initFixedArrayLarge(FixedArrayLarge *fa);
void initFixedArray(FixedArray *fa);
void initFixedArrayMassive(FixedArrayMassive *fam);

void addElement(FixedArray *fa, int element);
FixedArray mergeArrays(FixedArray *fa1, FixedArray *fa2);
FixedArrayLarge arrayUnion(FixedArrayLarge *fa1, FixedArray *fa2);
void printArray(FixedArray *fa);
bool isInArray(FixedArray *fa, int value);
bool isInLargeArray(FixedArrayLarge *fa, int value);
FixedArray differenceArrays(FixedArray *fa1, FixedArray *fa2);

#endif