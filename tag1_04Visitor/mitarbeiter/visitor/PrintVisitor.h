#pragma once

#include <iostream>
#include "AbstractMitarbeiterVisitor.h"
#include "../GehaltsEmpfaenger.h"
#include "../LohnEmpfaenger.h"

namespace mitarbeiter::visitor {

    /**
     * Konkrete Operation: Mitarbeiter ausgeben.
     * Die Operation lebt im Visitor, nicht in den Mitarbeiter-Klassen.
     * (Hier macht sie für beide Typen dasselbe; ein anderer Visitor könnte
     * Lohn- und Gehaltsempfänger völlig unterschiedlich behandeln.)
     */
    class PrintVisitor : public AbstractMitarbeiterVisitor {
    public:
        auto visit(LohnEmpfaenger &lohnEmpfaenger) -> void override {
            std::cout << lohnEmpfaenger << "\n";
        }

        auto visit(GehaltsEmpfaenger &gehaltsEmpfaenger) -> void override {
            std::cout << gehaltsEmpfaenger << "\n";
        }
    };

} // namespace mitarbeiter::visitor
