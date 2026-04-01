cmake_minimum_required(VERSION 4.1)
project(LAB2)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(LAB2
        App.cpp
        Bag.cpp
        Bag.h
        BagIterator.cpp
        BagIterator.h
        ExtendedTest.cpp
        ExtendedTest.h
        ShortTest.cpp
        ShortTest.h)
