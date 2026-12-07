#pragma once

/**
 * Das State-Interface: alle Operationen, die vom Zustand abhängen.
 * Der Kontext (Business) delegiert jeden Aufruf an den aktuellen Zustand.
 */
class State {
public:
    virtual ~State() = default;

    // Fachlogik
    virtual void drucken() = 0;

    // Zustandswechsel
    virtual void changeToA() = 0;
    virtual void changeToB() = 0;
};
