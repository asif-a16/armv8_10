#ifndef ARRAYS_H
#define ARRAYS_H

#define MAX_SIZE 28
#define FULL_BOARD_SIZE 64
#define MAX_MOVES 448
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
    int array[MAX_MOVES];
    int size;
} FixedArrayMassive;

void initFixedArrayMassive(FixedArrayMassive *fa);
void initFixedArrayLarge(FixedArrayLarge *fa);
void initFixedArray(FixedArray *fa);

void addElement(FixedArray *fa, int element);
void addElementMassive(FixedArrayMassive *fa, int element);
bool isInMassiveArray(FixedArrayMassive *fa, int value);
FixedArray mergeArrays(FixedArray *fa1, FixedArray *fa2);
FixedArrayMassive mergeArraysMassive(FixedArrayMassive *fa1, FixedArray *fa2);
FixedArrayLarge arrayUnion(FixedArrayLarge *fa1, FixedArray *fa2);
FixedArrayMassive arrayUnionMassive(FixedArrayMassive *fa1, FixedArray *fa2);
void printArray(FixedArray fa);
void printArrayMassive(FixedArrayMassive fa);
bool isInArray(FixedArray *fa, int value);
bool isInLargeArray(FixedArrayLarge *fa, int value);
bool isInMassiveArray(FixedArrayMassive *fa, int value);
FixedArray differenceArrays(FixedArray *fa1, FixedArray *fa2);

#endif