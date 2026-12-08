#pragma once

#include <iostream>
#include <memory>
#include <utility>
#include "../math/Calculator.h"

namespace client {

    /**
     * Der Client kennt nur das Interface "Calculator".
     * Ob dahinter ein nackter CalculatorImpl oder eine lange Decorator-Kette
     * steckt, ist ihm egal. Das ist der Kern der losen Kopplung.
     */
    class Client {
    public:
        explicit Client(std::unique_ptr<math::Calculator> calculator)
                : calculator_(std::move(calculator)) {}

        auto go() -> void {
            // Ergebnisse erst berechnen, dann ausgeben: Sonst liefe die Log-Ausgabe
            // eines Decorators mitten in die Zeile "3 + 4 = ..." hinein.
            const double sum = calculator_->add(3, 4);
            std::cout << "3 + 4  = " << sum << "\n";
            const double difference = calculator_->sub(10, 4);
            std::cout << "10 - 4 = " << difference << "\n";
        }

    private:
        std::unique_ptr<math::Calculator> calculator_;
    };

} // namespace client
