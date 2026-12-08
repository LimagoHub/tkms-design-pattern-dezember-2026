#pragma once

#include <iostream>
#include <memory>
#include <utility>
#include "Calculator.h"

namespace math {

    /**
     * Decorator: schreibt jeden Aufruf auf die Konsole und rechnet dann
     * über das umhüllte Objekt weiter.
     *
     * Ein Decorator ist selbst ein Calculator (gleiches Interface) und hat
     * zusätzlich einen Calculator (das umhüllte Objekt).
     * Besitz: Er ist Eigentümer (unique_ptr), die ganze Kette wird also
     * automatisch mit dem äußersten Decorator abgebaut.
     */
    class CalculatorLogger final : public Calculator {
    public:
        explicit CalculatorLogger(std::unique_ptr<Calculator> calculator)
                : calculator_(std::move(calculator)) {}

        auto add(double a, double b) -> double override {
            std::cout << "[Log] add(" << a << ", " << b << ")\n";   // zusätzliche Aufgabe ...
            return calculator_->add(a, b);                           // ... dann weiterreichen
        }

        auto sub(double a, double b) -> double override {
            std::cout << "[Log] sub(" << a << ", " << b << ")\n";
            return calculator_->sub(a, b);
        }

    private:
        std::unique_ptr<Calculator> calculator_;
    };

} // namespace math
