#pragma once

#include "../Konto.h"
#include "abstract_konto_visitor.h"

namespace composite::visitor {

    /**
     * Schreibt jedem Konto die Zinsen gut: saldo += saldo * zinssatz / 100.
     * Der Zinssatz wird im Konstruktor in Prozent übergeben (2.5 steht für 2,5 %).
     * Gruppen haben keinen Saldo, ihr visit() bleibt deshalb leer (Basisklasse).
     */
    class ZinsenVisitor : public abstract_konto_visitor {
    public:
        explicit ZinsenVisitor(double zinssatzInProzent) : zinssatz(zinssatzInProzent) {}

        auto visit(Konto &konto) -> void override {
            konto.setSaldo(konto.getSaldo() * (1.00 + zinssatz / 100.0));
        }

    private:
        const double zinssatz;
    };

} // namespace composite::visitor
