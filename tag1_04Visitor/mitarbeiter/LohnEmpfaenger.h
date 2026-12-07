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

        std::string toString() const override {
            return AbstractMitarbeiter::toString()
                   + ", Stundenlohn = " + std::to_string(stundenlohn)
                   + ", Arbeitszeit = " + std::to_string(arbeitszeit);
        }

        double getStundenlohn() const { return stundenlohn; }
        void setStundenlohn(double newStundenlohn) { stundenlohn = newStundenlohn; }

        double getArbeitszeit() const { return arbeitszeit; }
        void setArbeitszeit(double newArbeitszeit) { arbeitszeit = newArbeitszeit; }

        void accept(visitor::MitarbeiterVisitor &visitor) override {
            visitor.visit(*this);
        }
    private:
        double stundenlohn;
        double arbeitszeit;
    };
} // mitarbeiter
