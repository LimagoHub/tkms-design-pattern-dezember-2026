cmake_minimum_required(VERSION 4.4)
project(tag1_04Visitor)

set(CMAKE_CXX_STANDARD 17)

add_executable(tag1_04Visitor main.cpp
        mitarbeiter/AbstractMitarbeiter.h
        mitarbeiter/LohnEmpfaenger.h
        mitarbeiter/GehaltsEmpfaenger.h
        firma/Firma.h
        mitarbeiter/visitor/MitarbeiterVisitor.h
        mitarbeiter/visitor/AbstractMitarbeiterVisitor.h
        mitarbeiter/visitor/PrintVisitor.h
        mitarbeiter/visitor/ResetArbeitszeitVisitor.h
        mitarbeiter/visitor/StatistikVisitor.h)
