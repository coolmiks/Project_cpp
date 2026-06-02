cmake_minimum_required(VERSION 4.0)
project(projekty)

set(CMAKE_CXX_STANDARD 20)

add_executable(projekty main.cpp
        utils.cpp
        utils.h
        file_helper.cpp
        file_helper.h
        array_helper.cpp
        array_helper.h
)
