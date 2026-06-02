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
    srand(static_cast<unsigned int>(time(nullptr)));

    std::cout << "  Program do analizy czestosci tablicy   \n";
    showHelp();

    //struktura
    ProgramData data;
    int choice;

    while (true) {
        std::cout << "--- MENU GLOWNE ---\n";
        std::cout << "1. Wygeneruj plik (Liczby losowe)\n";
        std::cout << "2. Wygeneruj plik (Reczne wpisywanie liczb)\n"; // Nowość
        std::cout << "3. Wczytaj dane z pliku i oblicz wynik\n";
        std::cout << "4. Podglad zawartosci pliku tekstowego\n";     // Nowość
        std::cout << "5. Pokaz pomoc\n";
        std::cout << "6. Wyjdz z programu\n";

        choice = getValidatedInt("Wybierz opcje (1-6): ");

        switch (choice) {
            case 1: {
                std::string tempFile = getFilename("Podaj nazwe pliku (np. losowe.txt): ");

                // Zabezpieczenie przed nadpisaniem istniejącego pliku
                if (fileExists(tempFile)) {
                    if (!getYesNoDecision("[OSTRZEZENIE] Plik istnieje. Czy chcesz go nadpisac? (T/N): ")) {
                        std::cout << "Anulowano generowanie.\n\n";
                        break;
                    }
                }

                data.userFile = tempFile;
                int count = getPositiveInt("Ile liczb wylosowac? ");
                if (generateAndSaveData(data.userFile, count)) {
                    std::cout << "[SUKCES] Losowe dane zapisano w pliku: " << data.userFile << "\n\n";
                }
                break;
            }
            case 2: { // Nowy case dla ręcznego wprowadzania danych
                std::string tempFile = getFilename("Podaj nazwe pliku (np. reczne.txt): ");

                if (fileExists(tempFile)) {
                    if (!getYesNoDecision("[OSTRZEZENIE] Plik istnieje. Czy chcesz go nadpisac? (T/N): ")) {
                        std::cout << "Anulowano generowanie.\n\n";
                        break;
                    }
                }

                data.userFile = tempFile;
                int count = getPositiveInt("Ile liczb chcesz wpisac? ");
                if (manualInputAndSaveData(data.userFile, count)) {
                    std::cout << "[SUKCES] Dane wpisane recznie zapisano w pliku: " << data.userFile << "\n\n";
                }
                break;
            }
            case 3: {
                if (data.userFile.empty()) {
                    data.userFile = getFilename("Brak aktywnego pliku. Podaj nazwe do odczytu: ");
                }

                // Bezpieczne zwalnianie pamięci struktury przed alokacją nowej tablicy
                delete[] data.dynamicArray;

                data.dynamicArray = readDataFromFile(data.userFile, data.arraySize);

                if (data.dynamicArray != nullptr) {
                    std::cout << "\nRozmiar tablicy odczytany ze struktury: " << data.arraySize << "\n";
                    std::cout << "Elementy: ";
                    printArray(data.dynamicArray, data.arraySize);

                    int result = findMinMostFrequent(data.dynamicArray, data.arraySize);

                    std::cout << "=========================================\n";
                    std::cout << "WYNIK: Najczestsza najmniejsza liczba to: " << result << "\n";
                    std::cout << "=========================================\n";

                    if (saveResultToFile(data.userFile, result)) {
                        std::cout << "[INFO] Wynik dopisano do pliku: " << data.userFile << "\n\n";
                    }
                }
                break;
            }
            case 4: { // Nowy case dla podglądu pliku
                std::string fileToView = getFilename("Podaj nazwe pliku do podgladu: ");
                previewFileContent(fileToView);
                break;
            }
            case 5:
                showHelp();
                break;
            case 6:
                std::cout << "Zamykanie programu. Do widzenia!\n";
                delete[] data.dynamicArray; // Sprzątanie pamięci ze struktury
                return 0;
            default:
                std::cout << "[BLAD] Niepoprawny wybor w menu! Wybierz cyfre od 1 do 6.\n\n";
                break;
        }
    }
}