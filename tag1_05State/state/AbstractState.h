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

    void drucken() override {
        throw std::logic_error("Diese Funktion macht hier keinen Sinn.");
    }

    void changeToA() override {
        throw std::logic_error("Diese Funktion macht hier keinen Sinn.");
    }

    void changeToB() override {
        throw std::logic_error("Diese Funktion macht hier keinen Sinn.");
    }

protected:
    Business *getBusiness() const { return business; }

private:
    // Rückzeiger auf den Kontext, damit der Zustand den Wechsel selbst auslösen kann.
    // Roher Zeiger ohne Besitz: Der Kontext besitzt die Zustände, nicht umgekehrt.
    Business *business;
};
