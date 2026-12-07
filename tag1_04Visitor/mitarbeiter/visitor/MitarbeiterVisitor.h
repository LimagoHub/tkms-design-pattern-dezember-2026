//
// Created by JoachimWagner on 07.12.2026.
//

#pragma once
namespace mitarbeiter {
    // Vorwärtsdeklarationen genügen: Das Interface braucht die Klassen nur als
    // Referenz. So entsteht kein zirkulärer #include zwischen Visitor und Elementen.
    class GehaltsEmpfaenger;
    class LohnEmpfaenger;
}

namespace mitarbeiter::visitor {

    /**
     * Das Visitor-Interface: pro konkretem Element-Typ eine visit-Überladung.
     *
     * Der Preis des Patterns steckt genau hier: Kommt ein neuer Mitarbeiter-Typ
     * hinzu, muss jeder Visitor erweitert werden. Dafür kann man beliebig viele
     * neue Operationen (neue Visitors) ergänzen, ohne die Mitarbeiter-Klassen
     * anzufassen.
     */
    class MitarbeiterVisitor {
    public:
        virtual ~MitarbeiterVisitor() = default;

        virtual void visit(LohnEmpfaenger &lohnEmpfaenger) = 0;
        virtual void visit(GehaltsEmpfaenger &gehaltsEmpfaenger) = 0;
    };

} // namespace mitarbeiter::visitor
