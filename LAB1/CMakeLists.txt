cmake_minimum_required(VERSION 4.1)
project(LAB1)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(LAB1
        App.cpp
        ExtendedTest.cpp
        FixedCapBiMap.cpp
        FixedCapBiMapIterator.cpp
        ShortTest.cpp)
