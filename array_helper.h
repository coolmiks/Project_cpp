#ifndef ARRAY_HELPER_H
#define ARRAY_HELPER_H

#include <string>

// Struktura przechowująca dane programu
struct ProgramData {
    int* dynamicArray = nullptr;
    int arraySize = 0;
    std::string userFile = "";
};

void printArray(const int* array, int size);
int findMinMostFrequent(const int* array, int size);

#endif