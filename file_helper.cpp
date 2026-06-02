#include "file_helper.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include "utils.h"
//Sprawdza istnienie pliku
bool fileExists(const std::string& filename) {
    std::ifstream file(filename);
    return file.good();
}

//generowanie i zapis do pliku
bool generateAndSaveData(const std::string& filename, int size) {
    std::ofstream outFile(filename);
    if (!outFile) {
        std::cout << "[BLAD] Nie mozna utworzyc pliku!\n";
        return false;
    }

    outFile << size << "\n";
    for (int i = 0; i < size; ++i) {
        // Losowanie liczb z przedziału -50 50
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
        std::cout << "[BLAD] Bledny format naglowka pliku lub rozmiar <= 0!\n";
        return nullptr;
    }

    int* array = new int[outSize];
    for (int i = 0; i < outSize; ++i) {
        if (!(inFile >> array[i])) {
            std::cout << "[CRASH] Plik uszkodzony! Blad odczytu na pozycji (indeksie): " << i << "\n";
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
bool manualInputAndSaveData(const std::string& filename, int size) {
    std::ofstream outFile(filename);
    if (!outFile) {
        std::cout << "[BLAD] Nie mozna utworzyc pliku do zapisu!\n";
        return false;
    }

    outFile << size << "\n";
    std::cout << "Wprowadz po kolei " << size << " liczb całkowitych:\n";
    for (int i = 0; i < size; ++i) {
        std::string prompt = "Element [" + std::to_string(i) + "]: ";
        int userNum = getValidatedInt(prompt);
        outFile << userNum << (i == size - 1 ? "" : " ");
    }

    outFile.close();
    return true;
}
//wyswietlenie zawartości pliku
void previewFileContent(const std::string& filename) {
    std::ifstream inFile(filename);
    if (!inFile) {
        std::cout << "[BLAD] Plik '" << filename << "' nie istnieje. Nie ma czego wyswietlic.\n\n";
        return;
    }

    std::cout << "\n--- PODGLAD PLIKU: " << filename << " ---\n";
    std::string line;
    while (std::getline(inFile, line)) {
        std::cout << line << "\n";
    }
    std::cout << "------------------------------------\n\n";
    inFile.close();
}