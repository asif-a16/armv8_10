#ifndef ARRAYS_H
#define ARRAYS_H

#define MAX_SIZE 28

typedef struct {
    int array[MAX_SIZE];
    int size;
} FixedArray;

void addElement(FixedArray *fa, int element);
FixedArray mergeArrays(FixedArray *fa1, FixedArray *fa2);
void printArray(FixedArray *fa);
void initFixedArray(FixedArray *fa);

#endif