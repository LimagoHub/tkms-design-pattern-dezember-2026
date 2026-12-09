cmake_minimum_required(VERSION 4.4)
project(Tag3_02Bank)

set(CMAKE_CXX_STANDARD 17)

add_executable(Tag3_02Bank main.cpp
        composite/AbstractBankNode.h
        composite/Konto.h
        composite/KontoGruppe.h
        composite/visitor/konto_visitor.h
        composite/visitor/abstract_konto_visitor.h
        composite/visitor/PrintVisitor.h
        composite/visitor/KontoGruppenSaldenVisitor.h
        composite/visitor/WeltspartagVisitor.h
        composite/visitor/ZinsenVisitor.h)
