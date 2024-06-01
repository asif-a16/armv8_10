#ifndef ARRAYS_H
#define ARRAYS_H

#define MAX_MOVES_PAWN 4
#define MAX_MOVES_BNRK 14
#define MAX_MOVES 28
#define FULL_BOARD_SIZE 64
#include <stdbool.h>


typedef struct {
    int array[MAX_MOVES_PAWN];
    int size;
} FixedArrayTiny;

typedef struct {
    int array[MAX_MOVES_BNRK];
    int size;
} FixedArrayMedium;

typedef struct {
    int array[MAX_MOVES];
    int size;
} FixedArray;

typedef struct {
    int array[FULL_BOARD_SIZE];
    int size;
} FixedArrayLarge;

void initFixedArrayLarge(FixedArrayLarge *fa);
void initFixedArray(FixedArray *fa);
void initFixedArrayMedium(FixedArrayMedium *fa);
void initFixedArrayTiny(FixedArrayTiny *fa);
void addElement(FixedArray *fa, int element);
void addElementT(FixedArrayTiny *fa, int element);
void mergeArrays(FixedArray *fa1, FixedArray *fa2);
void unionLarge(FixedArrayLarge *fa1, FixedArray *fa2);
void printValidMoves(FixedArray fa);
bool isInArray(FixedArray *fa, int value);
bool isInLargeArray(FixedArrayLarge *fa, int value);
FixedArray differenceArrays(FixedArray *fa1, FixedArray *fa2);

#endif