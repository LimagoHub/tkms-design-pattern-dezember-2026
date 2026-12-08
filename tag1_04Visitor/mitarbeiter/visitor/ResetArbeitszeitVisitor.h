#pragma once

#include "AbstractMitarbeiterVisitor.h"
#include "../LohnEmpfaenger.h"

namespace mitarbeiter::visitor {

    /**
     * Setzt die Arbeitszeit der Lohnempfänger auf 0 zurück (z. B. zum Monatsende).
     * Gehaltsempfänger haben keine Arbeitszeit: Für sie erbt der Visitor das
     * "tut nichts" von AbstractMitarbeiterVisitor, es muss nichts überschrieben werden.
     * Der Visitor verändert die Mitarbeiter, die Klasse LohnEmpfaenger bleibt dafür unangetastet.
     */
    class ResetArbeitszeitVisitor : public AbstractMitarbeiterVisitor {
    public:
        // Ohne diese Zeile verdeckt die Überschreibung unten die geerbte
        // visit-Überladung für GehaltsEmpfaenger.
        using AbstractMitarbeiterVisitor::visit;

        auto visit(LohnEmpfaenger &lohnEmpfaenger) -> void override {
            lohnEmpfaenger.setArbeitszeit(0);
        }
    };

} // namespace mitarbeiter::visitor
