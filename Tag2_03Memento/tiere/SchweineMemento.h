#pragma once

/**
 * Das Memento-Interface: absichtlich ohne Methoden.
 * Wer ein Memento besitzt (der "Caretaker", hier main), kann es nur aufbewahren
 * und zurückgeben, aber nicht hineinsehen oder verändern. Den Inhalt kennt
 * nur das Schwein selbst (siehe Schwein.h).
 */
class SchweineMemento {
public:
    virtual ~SchweineMemento() = default;
};
