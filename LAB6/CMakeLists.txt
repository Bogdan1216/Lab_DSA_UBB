cmake_minimum_required(VERSION 4.2)
project(LAB6)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(LAB6
        App.cpp
        ExtendedTest.cpp
        ExtendedTest.h
        Matrix.cpp
        Matrix.h
        ShortTest.cpp
        ShortTest.h)
