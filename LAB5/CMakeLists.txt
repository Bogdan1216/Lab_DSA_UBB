cmake_minimum_required(VERSION 4.2)
project(LAB5)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(LAB5
        App.cpp
        ExtendedTest.cpp
        ExtendedTest.h
        Map.cpp
        Map.h
        MapIterator.cpp
        MapIterator.h
        ShortTest.cpp
        ShortTest.h)
