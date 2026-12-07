cmake_minimum_required(VERSION 4.4)
project(TrafficLight)

set(CMAKE_CXX_STANDARD 17)

add_executable(TrafficLight main.cpp
        trafficlight/state/TrafficLightState.h)
