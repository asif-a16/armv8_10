void addElement(int* arr, int* size, int maxSize, int element) {
    if (*size < maxSize) {
        arr[*size] = element;
        (*size)++;
    }
}

int* mergeArrays(int* arr1, int* arr2) {
    static int mergedArray[28];
    int size1 = 0;
    int size2 = 0;

    while (arr1[size1] != '\0') {
        size1++;
    }
    while (arr2[size2] != '\0') {
        size2++;
    }

    for (int i = 0; i < size1; i++) {
        mergedArray[i] = arr1[i];
    }

    for (int i = 0; i < size2; i++) {
        mergedArray[size1 + i] = arr2[i];
    }
    return mergedArray;
}