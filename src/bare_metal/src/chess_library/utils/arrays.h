#ifndef ARRAYS_H
#define ARRAYS_H

#define MAX_ENDPOINTS 8
#define MAX_MOVES_BNRK 14
#define MAX_MOVES 28
#define FULL_BOARD_SIZE 64
#define MAX 112
#define CIRCULAR_ARRAY_SIZE 10
#define NOTATION_LENGTH 16
#include <stdbool.h>
#include "my_string.h"

typedef struct {
  int array[MAX_ENDPOINTS];
  int size;
} FixedArraySmall;

typedef struct {
  int array[MAX_MOVES_BNRK];
  int size;
} FixedArrayMedium;

typedef struct {
  int array[MAX_MOVES];
  int size;
} FixedArray;

typedef struct {
  int array[MAX];
  int size;
} FixedArrayLarge;

typedef struct {
    char array[CIRCULAR_ARRAY_SIZE][NOTATION_LENGTH];
    int head;
} CircularArray;

void initCircularArray(CircularArray *ca);
void addElementCircular(CircularArray *ca, char* str);
void initFixedArrayLarge(FixedArrayLarge *fa);
void initFixedArray(FixedArray *fa);
void initFixedArrayMedium(FixedArrayMedium *fa);
void initFixedArraySmall(FixedArraySmall *fa);
void addElementLarge(FixedArrayLarge *fa, int element);
void addElement(FixedArray *fa, int element);
void addElementSmall(FixedArraySmall *fa, int element);
void mergeArrays(FixedArray *fa1, FixedArray *fa2);
void unionLarge(FixedArrayLarge *fa1, FixedArray *fa2);
void printArraySmall(FixedArraySmall *fa);
void printArray(FixedArray *fa);
void printArrayLarge(FixedArrayLarge *fa);
void printValidMoves(FixedArray fa);
bool isInArray(FixedArray *fa, int value);
bool isInLargeArray(FixedArrayLarge *fa, int value);
void cast(FixedArray *fa1, FixedArraySmall *fa2);
void mergeEndpoints(FixedArrayLarge *fa1, FixedArraySmall *fa2);
void mergeSmall(FixedArraySmall *fa1, FixedArraySmall *fa2);
void symmetricDifference(FixedArray *res, FixedArray *a, FixedArray *b);
void copyArray(FixedArray *dest, FixedArray *src);
void fullyClearFixedArray(FixedArray *fa);
FixedArray differenceArrays(FixedArray *fa1, FixedArray *fa2);

#endif