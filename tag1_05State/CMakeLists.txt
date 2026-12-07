cmake_minimum_required(VERSION 4.4)
project(tag1_05State)

set(CMAKE_CXX_STANDARD 17)

add_executable(tag1_05State main.cpp
        state/AbstractState.h
        state/StateA.cpp
        state/StateA.h
        state/StateB.h
        Business.cpp
        Business.h)
