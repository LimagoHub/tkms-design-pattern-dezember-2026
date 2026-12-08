//
// Created by JoachimWagner on 07.12.2026.
//

#pragma once
#include "AbstractMitarbeiter.h"
#include "visitor/MitarbeiterVisitor.h"

namespace mitarbeiter {
    class GehaltsEmpfaenger :public AbstractMitarbeiter{
    public:
        GehaltsEmpfaenger(const std::string &name, double gehalt)
                : AbstractMitarbeiter(name), gehalt(gehalt) {}

        auto toString() const -> std::string override {
            return AbstractMitarbeiter::toString() + ", Gehalt = " + std::to_string(gehalt);
        }

        auto getGehalt() const -> double { return gehalt; }
        auto setGehalt(double newGehalt) -> void { gehalt = newGehalt; }

        // Double Dispatch, Schritt 2: Hier ist der Typ von *this bekannt
        // (GehaltsEmpfaenger&). Deshalb wählt der Compiler die passende
        // visit-Überladung. Genau das kann die Firma allein nicht, denn sie
        // kennt ihre Mitarbeiter nur als AbstractMitarbeiter.
        auto accept(visitor::MitarbeiterVisitor &visitor) -> void override {
            visitor.visit(*this);
        }
    private:
        double gehalt;
    };
} // mitarbeiter
