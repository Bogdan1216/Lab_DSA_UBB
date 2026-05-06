cmake_minimum_required(VERSION 4.2)
project(LAB4)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(LAB4
        App.cpp
        ExtendedTest.cpp
        ExtendedTest.h
        IteratedList.cpp
        IteratedList.h
        ListIterator.cpp
        ListIterator.h
        ShortTest.cpp
        ShortTest.h)
