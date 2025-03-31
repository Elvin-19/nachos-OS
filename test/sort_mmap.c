#include "userlib/libnachos.h"
#include "userlib/syscall.h"

#define ARRAY_SIZE 10

void bubbleSort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

int main() {
    OpenFileId inputFile, outputFile;
    int *mappedArray;
    int size = ARRAY_SIZE * sizeof(int);

    inputFile = Open("input_array.txt");
    if (inputFile == -1) {
        n_printf("Error: Unable to open input file.\n");
        return -1;
    }

    mappedArray = (int *)Mmap(inputFile, size);
    if (mappedArray == (int *)-1) {
        n_printf("Error: Unable to map input file.\n");
        Close(inputFile);
        return -1;
    }

    n_printf("Array before sorting:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        n_printf("%d ", mappedArray[i]);
    }
    n_printf("\n");

    bubbleSort(mappedArray, ARRAY_SIZE);

    n_printf("Array after sorting:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        n_printf("%d ", mappedArray[i]);
    }
    n_printf("\n");

    outputFile = Open("sorted_array.txt");
    if (outputFile == -1) {
        n_printf("Error: Unable to open output file.\n");
        Close(inputFile);
        return -1;
    }

    Write((char *)mappedArray, size, outputFile);

    Close(inputFile);
    Close(outputFile);

    return 0;
}