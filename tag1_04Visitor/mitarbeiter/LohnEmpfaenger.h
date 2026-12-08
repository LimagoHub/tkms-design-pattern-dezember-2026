//
// Created by JoachimWagner on 07.12.2026.
//

#pragma once
#include "AbstractMitarbeiter.h"
#include "visitor/MitarbeiterVisitor.h"

namespace mitarbeiter {
    class LohnEmpfaenger : public AbstractMitarbeiter {
    public:
        LohnEmpfaenger(const std::string &name, double stundenlohn, double arbeitszeit)
                : AbstractMitarbeiter(name), stundenlohn(stundenlohn), arbeitszeit(arbeitszeit) {}

        auto toString() const -> std::string override {
            return AbstractMitarbeiter::toString()
                   + ", Stundenlohn = " + std::to_string(stundenlohn)
                   + ", Arbeitszeit = " + std::to_string(arbeitszeit);
        }

        auto getStundenlohn() const -> double { return stundenlohn; }
        auto setStundenlohn(double newStundenlohn) -> void { stundenlohn = newStundenlohn; }

        auto getArbeitszeit() const -> double { return arbeitszeit; }
        auto setArbeitszeit(double newArbeitszeit) -> void { arbeitszeit = newArbeitszeit; }

        auto accept(visitor::MitarbeiterVisitor &visitor) -> void override {
            visitor.visit(*this);
        }
    private:
        double stundenlohn;
        double arbeitszeit;
    };
} // mitarbeiter
