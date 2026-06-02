#include "utils.h"
#include <iostream>
#include <limits>

int getValidatedInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cout << "[BLAD] To nie jest poprawna liczba calkowita!\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int getPositiveInt(const std::string& prompt) {
    while (true) {
        int val = getValidatedInt(prompt);
        if (val > 0) return val;
        std::cout << "[BLAD] Rozmiar musi byc wiekszy od 0!\n";
    }
}

std::string getFilename(const std::string& prompt) {
    std::string name;
    std::cout << prompt;
    std::cin >> name;
    if (name.length() < 4 || name.substr(name.length() - 4) != ".txt") {
        name += ".txt";
    }
    return name;
}
bool getYesNoDecision(const std::string& prompt) {
    char choice;
    while (true) {
        std::cout << prompt;
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (choice == 'T' || choice == 't') return true;
        if (choice == 'N' || choice == 'n') return false;
        std::cout << "[BLAD] Wpisz 'T' (Tak) lub 'N' (Nie)!\n";
    }
}