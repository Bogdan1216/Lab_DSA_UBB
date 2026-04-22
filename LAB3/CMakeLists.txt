cmake_minimum_required(VERSION 4.2)
project(LAB3)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(LAB3
        App.cpp
        ExtendedTest.cpp
        ExtendedTest.h
        ShortTest.cpp
        ShortTest.h
        SMMIterator.cpp
        SMMIterator.h
        SortedMultiMap.cpp
        SortedMultiMap.h)
