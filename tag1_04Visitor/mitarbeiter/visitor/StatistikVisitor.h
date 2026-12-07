#pragma once

#include <cstddef>
#include <iostream>
#include "AbstractMitarbeiterVisitor.h"

namespace mitarbeiter::visitor {

    /**
     * Zählt Lohnempfänger, Gehaltsempfänger und alle Mitarbeiter in einem Durchlauf.
     * init() setzt die Zähler zurück, damit derselbe Visitor mehrfach benutzt werden kann.
     * dispose() gibt die Statistik aus. Die Gesamtzahl ist keine eigene Zählung,
     * sondern die Summe der beiden Gruppen.
     */
    class StatistikVisitor : public AbstractMitarbeiterVisitor {
    public:
        // Ohne diese Zeile verdeckt die Überschreibung unten die geerbten Methoden gleichen Namens.
        using AbstractMitarbeiterVisitor::visit;

        void init() override {
            lohnEmpfaenger = 0;
            gehaltsEmpfaenger = 0;
        }

        // Nach dem Durchlauf gibt der Visitor seine Statistik selbst aus.
        void dispose() override {
            std::cout << *this << "\n";
        }

        void visit(LohnEmpfaenger &) override {
            ++lohnEmpfaenger;
        }

        void visit(GehaltsEmpfaenger &) override {
            ++gehaltsEmpfaenger;
        }

        std::size_t getAnzahlLohnEmpfaenger() const { return lohnEmpfaenger; }
        std::size_t getAnzahlGehaltsEmpfaenger() const { return gehaltsEmpfaenger; }
        std::size_t getAnzahlMitarbeiter() const { return lohnEmpfaenger + gehaltsEmpfaenger; }

        friend std::ostream &operator<<(std::ostream &os, const StatistikVisitor &statistik) {
            return os << "Lohnempfänger: " << statistik.lohnEmpfaenger
                      << ", Gehaltsempfänger: " << statistik.gehaltsEmpfaenger
                      << ", Mitarbeiter gesamt: " << statistik.getAnzahlMitarbeiter();
        }

    private:
        std::size_t lohnEmpfaenger{0};
        std::size_t gehaltsEmpfaenger{0};
    };

} // namespace mitarbeiter::visitor
