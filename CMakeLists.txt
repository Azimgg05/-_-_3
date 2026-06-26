cmake_minimum_required(VERSION 3.20)

project(Informatics_Labs)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab2
        main_lab2.cpp
        Tests.cpp
        Algorithms.cpp
        main_lab2.cpp
        Lab3_Algorithms.cpp)


add_executable(lab3
        main_lab3.cpp
        time.cpp
        Algorithms.cpp
        Lab3_Algorithms.cpp
        Tests.cpp
        Lab3_Tests.cpp)