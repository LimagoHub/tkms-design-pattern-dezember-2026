cmake_minimum_required(VERSION 4.4)
project(tag1_01decorator)

set(CMAKE_CXX_STANDARD 17)

add_executable(tag1_01decorator main.cpp
        math/Calculator.h
        Client.h
        math/CalculatorImpl.h
        math/CalculatorLogger.h
        math/CalculatorSecure.h)
