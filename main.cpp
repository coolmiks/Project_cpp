#include <iostream>
#include <cstdlib>
#include <ctime>
#include "imgui.h"
#include "imgui-SFML.h"
#include <SFML/Graphics.hpp>
#include "array_helper.h"
#include "file_helper.h"

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    // W SFML 3 VideoMode przyjmuje obiekt Vector2u zamiast szerokości i wysokości osobno
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Analizator Czestosci - SFML 3.1.0");
    window.setFramerateLimit(60);

    if (!ImGui::SFML::Init(window)) return -1;

    ProgramData data;
    int itemsToGenerate = 10;
    sf::Clock deltaClock;

    while (window.isOpen()) {
        // NOWOŚĆ W SFML 3: Bezpieczna pętla zdarzeń oparta na std::optional
        while (const std::optional<sf::Event> event = window.pollEvent()) {
            ImGui::SFML::ProcessEvent(window, *event);

            // Sprawdzamy czy zdarzenie to zamknięcie okna za pomocą metody is()
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        ImGui::SFML::Update(window, deltaClock.restart());

        // --- RYSOWANIE GUI (Dear ImGui pozostaje bez zmian) ---
        ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(780, 580), ImGuiCond_Always);

        ImGui::Begin("Panel Sterowania Projektu (SFML 3)", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize);

        ImGui::Text("Program realizuje zadanie szukania najmniejszego lidera czestosci w przedziale (-50,50).");
        ImGui::Separator();

        ImGui::InputText("Nazwa pliku tekstowego", data.filenameBuffer, IM_ARRAYSIZE(data.filenameBuffer));
        data.userFile = std::string(data.filenameBuffer);

        ImGui::SliderInt("Liczba elementow", &itemsToGenerate, 1, 100);

        if (ImGui::Button("1. Wygeneruj liczby losowe")) {
            if (generateAndSaveData(data.userFile, itemsToGenerate)) {
                data.filePreviewText = getFileContentForPreview(data.userFile);
            }
        }

        ImGui::SameLine();
        if (ImGui::Button("2. Wczytaj dane z pliku i oblicz lidera")) {
            delete[] data.dynamicArray;
            data.dynamicArray = readDataFromFile(data.userFile, data.arraySize);

            if (data.dynamicArray != nullptr) {
                data.lastResult = findMinMostFrequent(data.dynamicArray, data.arraySize);
                data.hasResult = true;
                saveResultToFile(data.userFile, data.lastResult);
                data.filePreviewText = getFileContentForPreview(data.userFile);
            }
        }

        ImGui::Separator();

        if (data.hasResult) {
            ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "WYNIK ANALIZY pliku %s:", data.userFile.c_str());
            ImGui::Text("Odczytany rozmiar tablicy dynamicznej: %d", data.arraySize);
            ImGui::Text("Najczestsza (najmniejsza z nich) liczba to: ");
            ImGui::SameLine();
            ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1.0f), "%d", data.lastResult);
        }

        ImGui::Separator();

        ImGui::Text("Podglad surowej zawartosci pliku tekstowego:");
        ImGui::BeginChild("PreviewRegion", ImVec2(0, 200), true, ImGuiWindowFlags_HorizontalScrollbar);
        if (data.filePreviewText.empty()) {
            ImGui::TextUnformatted("Kliknij wygenerowanie lub wczytanie danych, aby zobaczyc zawartosc pliku.");
        } else {
            ImGui::TextUnformatted(data.filePreviewText.c_str());
        }
        ImGui::EndChild();

        ImGui::End();
        // --- KONIEC GUI ---

        window.clear();
        ImGui::SFML::Render(window);
        window.display();
    }

    delete[] data.dynamicArray;
    ImGui::SFML::Shutdown();
    return 0;
}