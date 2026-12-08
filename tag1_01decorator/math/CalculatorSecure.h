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

        auto add(double a, double b) -> double override {
            std::cout << "Du kommst hier nicht rein" << std::endl;
            return calculator->add(a, b);
        }

        auto sub(double a, double b) -> double override {
            return calculator->sub(a, b);
        }
    };
}
