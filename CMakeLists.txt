cmake_minimum_required(VERSION 3.20)
project(projekty CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# === 1. ŚCIEŻKA DO SFML 3.1.0 Z TWOJEGO DYSKU ===
set(SFML_DIR "D:/SFML-3.1.0-windows-gcc-14.2.0-mingw-64-bit/SFML-3.1.0/lib/cmake/SFML" CACHE PATH "Path to SFML3" FORCE)
find_package(SFML 3.0 REQUIRED COMPONENTS Graphics Window System)

include(FetchContent)

# === 2. NOWOŚĆ: Automatycznie pobieramy oficjalne, czyste Dear ImGui ===
FetchContent_Declare(
        imgui
        GIT_REPOSITORY https://github.com/ocornut/imgui.git
        GIT_TAG        v1.91.5 # Stabilna, najnowsza wersja ImGui
)
FetchContent_MakeAvailable(imgui)

# Informujemy wtyczkę imgui-sfml, gdzie leżą pobrane przed chwilą pliki 'imgui.h'
set(IMGUI_DIR "${imgui_SOURCE_DIR}" CACHE PATH "Path to ImGui source" FORCE)

# === 3. Pobieramy nowoczesne ImGui-SFML dopasowane do SFML 3 ===
FetchContent_Declare(
        imgui-sfml
        GIT_REPOSITORY https://github.com/SFML/imgui-sfml.git
        GIT_TAG        master
)
FetchContent_MakeAvailable(imgui-sfml)

# Definicja Twojego pliku wykonywalnego
add_executable(projekty
        main.cpp
        utils.cpp
        utils.h
        file_helper.cpp
        file_helper.h
        array_helper.cpp
        array_helper.h
)

# Podpięcie bibliotek i linkowanie
target_link_libraries(projekty PRIVATE SFML::Graphics ImGui-SFML)