cmake_minimum_required(VERSION 4.4)
project(tag1_06TrafficLight)

set(CMAKE_CXX_STANDARD 17)

add_executable(tag1_06TrafficLight main.cpp
        trafficlight/TrafficLight.cpp
        trafficlight/TrafficLight.h
        trafficlight/state/TrafficLightState.h
        trafficlight/state/AbstractTrafficLightState.h
        trafficlight/state/AbstractTrafficLightColorState.h
        trafficlight/state/OffState.h
        trafficlight/state/RedState.h
        trafficlight/state/GreenState.h)
