#pragma once

/**
 * Das State-Interface: alle Operationen, die vom Zustand abhängen.
 * Der Kontext (Business) delegiert jeden Aufruf an den aktuellen Zustand.
 */
class State {
public:
    virtual ~State() = default;

    // Fachlogik
    virtual auto drucken() -> void = 0;

    // Zustandswechsel
    virtual auto changeToA() -> void = 0;
    virtual auto changeToB() -> void = 0;
};
