#include "file_helper.h"
#include <iostream>
#include <fstream>
#include <cstdlib>

bool generateAndSaveData(const std::string& filename, int size) {
    std::ofstream outFile(filename);
    if (!outFile) {
        std::cout << "[BLAD] Nie mozna utworzyc pliku!\n";
        return false;
    }

    outFile << size << "\n";
    for (int i = 0; i < size; ++i) {
        // Losowanie liczb z przedziału [-49, 49], czyli otwartego (-50, 50)
        int randomNum = (rand() % 99) - 49; 
        outFile << randomNum << (i == size - 1 ? "" : " ");
    }
    
    outFile.close();
    return true;
}

int* readDataFromFile(const std::string& filename, int& outSize) {
    std::ifstream inFile(filename);
    if (!inFile) {
        std::cout << "[BLAD] Plik '" << filename << "' nie istnieje!\n";
        outSize = 0;
        return nullptr;
    }

    if (!(inFile >> outSize) || outSize <= 0) {
        std::cout << "[BLAD] Bledny format lub rozmiar tablicy!\n";
        return nullptr;
    }

    int* array = new int[outSize];
    for (int i = 0; i < outSize; ++i) {
        if (!(inFile >> array[i])) {
            std::cout << "[BLAD] Blad odczytu elementu na indeksie " << i << "!\n";
            delete[] array;
            return nullptr;
        }
    }

    inFile.close();
    return array;
}

bool saveResultToFile(const std::string& filename, int result) {
    std::ofstream outFile(filename, std::ios::app); // Dopisywanie na koncu pliku
    if (!outFile) return false;
    
    outFile << "\nNajczestsza najmniejsza liczba: " << result << "\n";
    outFile.close();
    return true;
}