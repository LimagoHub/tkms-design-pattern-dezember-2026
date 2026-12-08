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

        auto init() -> void override {
            lohnEmpfaenger = 0;
            gehaltsEmpfaenger = 0;
        }

        // Nach dem Durchlauf gibt der Visitor seine Statistik selbst aus.
        auto dispose() -> void override {
            std::cout << *this << "\n";
        }

        auto visit(LohnEmpfaenger &) -> void override {
            ++lohnEmpfaenger;
        }

        auto visit(GehaltsEmpfaenger &) -> void override {
            ++gehaltsEmpfaenger;
        }

        auto getAnzahlLohnEmpfaenger() const -> std::size_t { return lohnEmpfaenger; }
        auto getAnzahlGehaltsEmpfaenger() const -> std::size_t { return gehaltsEmpfaenger; }
        auto getAnzahlMitarbeiter() const -> std::size_t { return lohnEmpfaenger + gehaltsEmpfaenger; }

        friend auto operator<<(std::ostream &os, const StatistikVisitor &statistik) -> std::ostream & {
            return os << "Lohnempfänger: " << statistik.lohnEmpfaenger
                      << ", Gehaltsempfänger: " << statistik.gehaltsEmpfaenger
                      << ", Mitarbeiter gesamt: " << statistik.getAnzahlMitarbeiter();
        }

    private:
        std::size_t lohnEmpfaenger{0};
        std::size_t gehaltsEmpfaenger{0};
    };

} // namespace mitarbeiter::visitor
