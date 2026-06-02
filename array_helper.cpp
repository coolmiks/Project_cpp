#include "array_helper.h"
#include <iostream>

void printArray(const int* array, int size) {
    if (!array) return;
    std::cout << "[ ";
    for (int i = 0; i < size; ++i) {
        std::cout << array[i] << (i == size - 1 ? "" : ", ");
    }
    std::cout << " ]\n";
}

int findMinMostFrequent(const int* array, int size) {
    const int OFFSET = 50; // Przesunięcie, by liczby ujemne mapować na indeksy od 1 do 99
    int counters[100] = {0};

    for (int i = 0; i < size; ++i) {
        counters[array[i] + OFFSET]++;
    }

    int maxCount = 0;
    int targetValue = 0;

    // Przechodzenie pętli od 0 do 100 gwarantuje, ze przy tej samej liczbie wystapien,
    // jako pierwsza zapisze sie mniejsza wartość (kryterium najmniejszej liczby)
    for (int i = 0; i < 100; ++i) {
        if (counters[i] > maxCount) {
            maxCount = counters[i];
            targetValue = i - OFFSET;
        }
    }

    return targetValue;
}