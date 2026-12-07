//
// Created by JoachimWagner on 07.12.2026.
//

#pragma once
#include <iostream>
#include <memory>

#include "Calculator.h"

namespace math {
    class CalculatorSecure: public Calculator {
        std::unique_ptr<Calculator> calculator;
    public:
        explicit CalculatorSecure(std::unique_ptr<Calculator> calculator)
            : calculator(std::move(calculator)) {
        }

        double add(double a, double b) override {
            std::cout << "Du kommst hier nicht rein" << std::endl;
            return calculator->add(a, b);
        }

        double sub(double a, double b) override {
            return calculator->sub(a, b);
        }
    };
}
