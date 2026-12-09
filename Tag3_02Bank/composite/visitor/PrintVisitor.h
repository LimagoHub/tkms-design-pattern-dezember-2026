#pragma once

#include <iostream>
#include "../Konto.h"
#include "../KontoGruppe.h"
#include "abstract_konto_visitor.h"

namespace composite::visitor {

    /// Gibt jeden besuchten Knoten aus.
    class PrintVisitor : public abstract_konto_visitor {
    public:
        auto visit(Konto &konto) -> void override {
            std::cout << konto << std::endl;
        }

        auto visit(KontoGruppe &kontoGruppe) -> void override {
            std::cout << kontoGruppe << std::endl;
        }
    };

} // namespace composite::visitor
