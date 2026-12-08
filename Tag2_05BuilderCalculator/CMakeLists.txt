cmake_minimum_required(VERSION 3.16)
project(Tag2_05BuilderCalculator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if (MSVC)
    add_compile_options(/utf-8 /W4)
else ()
    add_compile_options(-Wall -Wextra -pedantic)
endif ()

add_executable(Tag2_05BuilderCalculator main.cpp
        client/Client.h
        math/Calculator.h
        math/CalculatorImpl.h
        math/CalculatorLogger.h
        math/CalculatorSecure.h
        math/CalculatorBuilder.h)
