#pragma once

#include "MitarbeiterVisitor.h"

namespace mitarbeiter::visitor {

    /**
     * Bequeme Basisklasse: init, dispose und alle visit-Methoden tun nichts.
     * Ein konkreter Visitor überschreibt nur die Typen, die ihn interessieren.
     */
    class AbstractMitarbeiterVisitor : public MitarbeiterVisitor {
    public:
        auto init() -> void override {}
        auto dispose() -> void override {}
        auto visit(LohnEmpfaenger &) -> void override {/*nop*/}
        auto visit(GehaltsEmpfaenger &) -> void override {/*nop*/}
    };

} // namespace mitarbeiter::visitor
