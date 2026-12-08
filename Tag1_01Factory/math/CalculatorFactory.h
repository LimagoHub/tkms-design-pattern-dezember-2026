#pragma once

#include <memory>
#include "Calculator.h"
#include "CalculatorImpl.h"
#include "CalculatorLogger.h"
#include "CalculatorSecure.h"

namespace math {

    /**
     * Einfache Fabrik (Simple Factory): Sie entscheidet, WELCHE Objekte
     * erzeugt und in WELCHER Reihenfolge zusammengesteckt werden.
     *
     * Vorteil: Der Aufrufer muss weder die konkreten Klassen noch die richtige
     * Decorator-Reihenfolge kennen. Er beschreibt nur, was er will (Options).
     * Neue Decorators lassen sich ergänzen, ohne dass Aufrufer sich ändern.
     */
    class CalculatorFactory {
    public:
        /// Beschreibt die gewünschte Ausstattung. Standard: nackter Rechner.
        struct Options {
            bool logging{false};
            bool secure{false};
        };

        // (Zwei Überladungen statt "options = {}": Ein Standardargument vom Typ einer
        // verschachtelten Klasse mit Initialisierern wird von GCC/Clang abgelehnt.)
        //
        // Rückgabe als unique_ptr: Der Aufrufer wird Eigentümer. Wer ein
        // shared_ptr braucht, kann ein unique_ptr jederzeit dorthin verschieben.
        static auto create() -> std::unique_ptr<Calculator> {
            return create(Options{});
        }

        static auto create(const Options &options) -> std::unique_ptr<Calculator> {
            std::unique_ptr<Calculator> calc = std::make_unique<CalculatorImpl>();

            // Feste Reihenfolge, von innen nach außen. Secure steht ganz außen,
            // damit die Zugangsprüfung vor allem anderen läuft.
            if (options.logging) {
                calc = std::make_unique<CalculatorLogger>(std::move(calc));
            }
            if (options.secure) {
                calc = std::make_unique<CalculatorSecure>(std::move(calc));
            }
            return calc;
        }
    };

} // namespace math

// Hinweis zum Entwurf: Die Konfiguration wird als Parameter übergeben und
// NICHT in statischen Variablen der Fabrik abgelegt. Statische Setter
// (setLogger(true) ...) wären globaler Zustand: Ein Aufruf irgendwo im
// Programm würde alle späteren create()-Aufrufe verändern, und Tests würden
// sich gegenseitig beeinflussen.
