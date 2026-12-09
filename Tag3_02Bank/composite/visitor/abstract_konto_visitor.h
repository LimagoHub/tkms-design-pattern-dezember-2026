#pragma once

#include "konto_visitor.h"

namespace composite::visitor {

    /// Bequeme Basisklasse: Alle Methoden tun nichts. Unterklassen überschreiben nur das Nötige.
    class abstract_konto_visitor : public konto_visitor {
    public:
        auto init() -> void override {}
        auto dispose() -> void override {}
        auto visit(Konto &) -> void override {}
        auto visit(KontoGruppe &) -> void override {}
    };

} // namespace composite::visitor
