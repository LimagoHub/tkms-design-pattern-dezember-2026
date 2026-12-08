#pragma once

#include <stdexcept>
#include "../Business.h"
#include "State.h"

/**
 * Basisklasse mit Standardverhalten: "In diesem Zustand nicht erlaubt".
 * Konkrete Zustände überschreiben nur, was in ihnen erlaubt ist.
 * So muss nicht jeder Zustand jede unzulässige Operation selbst behandeln.
 */
class AbstractState : public State {
public:
    explicit AbstractState(Business *business) : business(business) {}

    auto drucken() -> void override {
        throw std::logic_error("Diese Funktion macht hier keinen Sinn.");
    }

    auto changeToA() -> void override {
        throw std::logic_error("Diese Funktion macht hier keinen Sinn.");
    }

    auto changeToB() -> void override {
        throw std::logic_error("Diese Funktion macht hier keinen Sinn.");
    }

protected:
    auto getBusiness() const -> Business * { return business; }

private:
    // Rückzeiger auf den Kontext, damit der Zustand den Wechsel selbst auslösen kann.
    // Roher Zeiger ohne Besitz: Der Kontext besitzt die Zustände, nicht umgekehrt.
    Business *business;
};
