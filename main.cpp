#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>
#include "utils.h"
#include "file_helper.h"
#include "array_helper.h"

void showHelp() {
    std::cout << "\n--- POMOC PROGRAMU ---\n";
    std::cout << "1. Generujesz nowy plik, podajac jego nazwe i ilosc losowanych liczb.\n";
    std::cout << "2. Wczytujesz plik - program automatycznie tworzy dynamiczna tablice,\n";
    std::cout << "   wyszukuje wartosc pojawiajaca sie najczesciej i zapisuje wynik.\n";
    std::cout << "3. Jesli kilka liczb ma te sama czestosc, program wybierze najmniejsza z nich.\n";
    std::cout << "----------------------\n\n";
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr))); // Inicjalizacja generatora rand()

    std::cout << "=========================================\n";
    std::cout << "  Program do analizy czestosci tablicy   \n";
    std::cout << "=========================================\n";
    showHelp();

    std::string userFile = "";
    int* dynamicArray = nullptr;
    int arraySize = 0;
    int choice;

    while (true) {
        std::cout << "--- MENU GLOWNE ---\n";
        std::cout << "1. Wygeneruj plik z losowymi liczbami\n";
        std::cout << "2. Wczytaj dane z pliku i oblicz wynik\n";
        std::cout << "3. Pokaz pomoc\n";
        std::cout << "4. Wyjdz z programu\n";

        choice = getValidatedInt("Wybierz opcje (1-4): ");

        switch (choice) {
            case 1: {
                userFile = getFilename("Podaj nazwe pliku (np. dane.txt): ");
                int count = getPositiveInt("Ile liczb wylosowac? ");
                if (generateAndSaveData(userFile, count)) {
                    std::cout << "[SUKCES] Dane zapisano w pliku: " << userFile << "\n\n";
                }
                break;
            }
            case 2: {
                if (userFile.empty()) {
                    userFile = getFilename("Brak aktywnego pliku. Podaj nazwe do odczytu: ");
                }

                // Zwolnienie starej pamięci przy ponownym wczytaniu
                delete[] dynamicArray;

                dynamicArray = readDataFromFile(userFile, arraySize);

                if (dynamicArray != nullptr) {
                    std::cout << "\nRozmiar tablicy: " << arraySize << "\n";
                    std::cout << "Elementy: ";
                    printArray(dynamicArray, arraySize);

                    int result = findMinMostFrequent(dynamicArray, arraySize);

                    std::cout << "=========================================\n";
                    std::cout << "WYNIK: Najczestsza najmniejsza liczba to: " << result << "\n";
                    std::cout << "=========================================\n";

                    if (saveResultToFile(userFile, result)) {
                        std::cout << "[INFO] Wynik dopisano do pliku: " << userFile << "\n\n";
                    }
                }
                break;
            }
            case 3:
                showHelp();
                break;
            case 4:
                std::cout << "Zamykanie programu. Do widzenia!\n";
                delete[] dynamicArray; // Sprzątanie końcowe
                return 0;
            default:
                std::cout << "[BLAD] Niepoprawny wybor w menu! Sprobuj ponownie.\n\n";
                break;
        }
    }
}