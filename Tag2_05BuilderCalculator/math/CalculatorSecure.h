#pragma once

#include <iostream>
#include <memory>
#include <utility>
#include "Calculator.h"

namespace math {

    /**
     * Decorator: simuliert eine Zugangsprüfung vor jedem Aufruf.
     * Hier nur als Ausgabe; in echt stünde an dieser Stelle die Prüfung.
     *
     * Ein Decorator könnte an dieser Stelle auch entscheiden, das umhüllte
     * Objekt gar nicht aufzurufen (z. B. bei Sicherheit oder Caching).
     */
    class CalculatorSecure final : public Calculator {
    public:
        explicit CalculatorSecure(std::unique_ptr<Calculator> calculator)
                : calculator_(std::move(calculator)) {}

        auto add(double a, double b) -> double override {
            std::cout << "[Secure] Zugang geprüft\n";
            return calculator_->add(a, b);
        }

        auto sub(double a, double b) -> double override {
            std::cout << "[Secure] Zugang geprüft\n";
            return calculator_->sub(a, b);
        }

    private:
        std::unique_ptr<Calculator> calculator_;
    };

} // namespace math
