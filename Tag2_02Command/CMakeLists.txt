cmake_minimum_required(VERSION 4.4)
project(Tag2_02Command)

set(CMAKE_CXX_STANDARD 17)

add_executable(Tag2_02Command main.cpp
        math/Calculator.h
        math/CalculatorMemento.h
        command/Command.h
        command/AbstractQuery.h
        command/AddCommand.h
        command/SubCommand.h
        command/MultCommand.h
        command/DivCommand.h
        command/PrintCommand.h
        command/CommandFactory.h
        command/ClearCommand.h
        command/AbstractCommand.h
        command/CommandHistory.h)
