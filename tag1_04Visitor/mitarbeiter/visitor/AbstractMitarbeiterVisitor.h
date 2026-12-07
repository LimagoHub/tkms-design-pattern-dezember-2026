#pragma once

#include "MitarbeiterVisitor.h"

namespace mitarbeiter::visitor {

    /**
     * Bequeme Basisklasse: Alle visit-Methoden tun nichts.
     * Ein konkreter Visitor überschreibt nur die Typen, die ihn interessieren.
     */
    class AbstractMitarbeiterVisitor : public MitarbeiterVisitor {
    public:
        void visit(LohnEmpfaenger &) override {/*nop*/}
        void visit(GehaltsEmpfaenger &) override {/*nop*/}
    };

} // namespace mitarbeiter::visitor
