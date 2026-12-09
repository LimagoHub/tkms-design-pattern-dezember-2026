#pragma once

#include "../Konto.h"
#include "abstract_konto_visitor.h"

namespace composite::visitor {

    /**
     * Weltspartag: Jedes Konto bekommt 5 Euro gutgeschrieben.
     * Gruppen haben keinen Saldo, ihr visit() bleibt deshalb leer (Basisklasse).
     */
    class WeltspartagVisitor : public abstract_konto_visitor {
    public:
        static constexpr double GUTSCHRIFT = 5.0;

        auto visit(Konto &konto) -> void override {
            konto.setSaldo(konto.getSaldo() + GUTSCHRIFT);
        }
    };

} // namespace composite::visitor
