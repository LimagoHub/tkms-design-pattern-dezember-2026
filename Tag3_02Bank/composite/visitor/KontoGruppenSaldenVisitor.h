#pragma once

#include <iostream>
#include "../Konto.h"
#include "abstract_konto_visitor.h"

namespace composite::visitor {

    /**
     * Summiert die Salden aller Konten im besuchten Teilbaum.
     * Zeigt den Nutzen von init() und dispose(): Die Summe wird vor dem
     * Durchlauf auf 0 gesetzt und am Ende ausgegeben. Gruppen selbst haben
     * keinen Saldo, ihr visit() bleibt deshalb leer (Basisklasse).
     */
    class KontoGruppenSaldenVisitor : public abstract_konto_visitor {
    public:
        auto init() -> void override { saldo = 0; }

        auto dispose() -> void override {
            std::cout << "Summe: " << saldo << std::endl;
        }

        auto visit(Konto &konto) -> void override {
            saldo += konto.getSaldo();
        }

        auto getSaldo() const -> double { return saldo; }

    private:
        double saldo{0};
    };

} // namespace composite::visitor
