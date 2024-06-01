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

void initFixedArrayLarge(FixedArrayLarge *fa);
void initFixedArray(FixedArray *fa);
void addElement(FixedArray *fa, int element);
void mergeArrays(FixedArray *fa1, FixedArray *fa2);
void unionLarge(FixedArrayLarge *fa1, FixedArray *fa2);
void printValidMoves(FixedArray fa);
bool isInArray(FixedArray *fa, int value);
bool isInLargeArray(FixedArrayLarge *fa, int value);
FixedArray differenceArrays(FixedArray *fa1, FixedArray *fa2);

#endif