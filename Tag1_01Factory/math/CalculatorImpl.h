#pragma once

#include "Calculator.h"

namespace math {

    /**
     * Die eigentliche Fachlogik (die "ConcreteComponent").
     * Sie weiß nichts von Logging, Sicherheit oder anderen Decorators.
     */
    class CalculatorImpl final : public Calculator {
    public:
        auto add(double a, double b) -> double override { return a + b; }

        // Absicht: sub wird über add ausgedrückt.
        // Wichtig für das Decorator-Verständnis: Dieser Aufruf geht direkt an
        // CalculatorImpl::add und NICHT zurück durch die Decorators. Ein Logger
        // sieht deshalb nur "sub", nie das interne "add". Decorators umhüllen
        // das Objekt von außen und bekommen interne Aufrufe nicht mit.
        auto sub(double a, double b) -> double override { return add(a, -b); }
    };

} // namespace math
