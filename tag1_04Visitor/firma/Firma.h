//
// Created by JoachimWagner on 07.12.2026.
//

#pragma once
#include <algorithm>
#include <functional>
#include <iostream>
#include <vector>

#include "../mitarbeiter/AbstractMitarbeiter.h"
#include "../mitarbeiter/visitor/MitarbeiterVisitor.h"


namespace firma {
    class Firma {
    public:
        void addMitarbeiter(mitarbeiter::AbstractMitarbeiter &mitarbeiter) {
            mitarbeiters.push_back(std::ref(mitarbeiter));
        }

        // Entfernt den Mitarbeiter aus der Firma. Verglichen wird die Adresse:
        // Zwei verschiedene Mitarbeiter mit gleichem Namen bleiben unterscheidbar.
        // Das Objekt selbst wird nicht zerstört, es gehört der Firma ja nicht.
        void removeMitarbeiter(mitarbeiter::AbstractMitarbeiter &mitarbeiter) {
            mitarbeiters.erase(
                    std::remove_if(mitarbeiters.begin(), mitarbeiters.end(),
                                   [&mitarbeiter](const auto &eintrag) {
                                       return &eintrag.get() == &mitarbeiter;
                                   }),
                    mitarbeiters.end());   // erase-remove-Idiom
        }

        void ausgabe() const {
            for (auto &mitarbeiter : mitarbeiters) {
               std::cout << mitarbeiter.get() << std::endl;
            }
        }

        void iterate(mitarbeiter::visitor::MitarbeiterVisitor &visitor) {
            visitor.init();
            for (auto &mitarbeiter : mitarbeiters) {
                //visitor.visit(mitarbeiter.get());
                mitarbeiter.get().accept(visitor);
            }
            visitor.dispose();
        }

    private:
        std::vector<std::reference_wrapper<mitarbeiter::AbstractMitarbeiter>> mitarbeiters;
    };
} // firma
