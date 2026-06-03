#ifndef ARRAY_HELPER_H
#define ARRAY_HELPER_H

#include <string>

// Struktura przechowująca dane programu
struct ProgramData {
    int* dynamicArray = nullptr;
    int arraySize = 0;
    std::string userFile = "tablica.txt";

    // Bufory potrzebne dla okienek GUI
    char filenameBuffer[128] = "tablica.txt";
    int lastResult = 0;
    bool hasResult = false;
    std::string filePreviewText = "";
};

void printArray(const int* array, int size);
int findMinMostFrequent(const int* array, int size);

#endif