#pragma once

#include <memory>
#include "Calculator.h"
#include "CalculatorImpl.h"
#include "CalculatorLogger.h"
#include "CalculatorSecure.h"

namespace math {

    /**
     * Alternative zur CalculatorFactory: Statt eines Options-Objekts, das man
     * füllt und übergibt, beschreibt man die gewünschte Ausstattung Schritt für
     * Schritt. Der Aufruf liest sich wie ein Satz:
     *
     *     CalculatorBuilder().withLogging().withSecure().build();
     *
     * Factory und Builder lösen dasselbe Problem. Die Factory ist kürzer, wenn es
     * wenige feste Varianten gibt. Der Builder lohnt sich, wenn viele optionale
     * Angaben dazukommen oder die Angaben nacheinander gesammelt werden.
     */
    class CalculatorBuilder {
    public:
        auto withLogging() -> CalculatorBuilder & {
            logging_ = true;
            return *this;
        }

        auto withSecure() -> CalculatorBuilder & {
            secure_ = true;
            return *this;
        }

        // Baut jedes Mal eine neue Kette. Der Builder bleibt unverändert und
        // kann für weitere, auch andere Rechner weiterverwendet werden.
        auto build() const -> std::unique_ptr<Calculator> {
            std::unique_ptr<Calculator> calc = std::make_unique<CalculatorImpl>();

            // Feste Reihenfolge, von innen nach außen, unabhängig davon, in welcher
            // Reihenfolge withLogging() und withSecure() aufgerufen wurden.
            // Secure steht ganz außen, damit die Zugangsprüfung vor allem anderen läuft.
            if (logging_) {
                calc = std::make_unique<CalculatorLogger>(std::move(calc));
            }
            if (secure_) {
                calc = std::make_unique<CalculatorSecure>(std::move(calc));
            }
            return calc;
        }

    private:
        bool logging_{false};
        bool secure_{false};
    };

} // namespace math
