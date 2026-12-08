//
// Created by JoachimWagner on 07.12.2026.
//

#pragma once
#include <iostream>
#include <memory>
#include <ostream>

#include "Calculator.h"

namespace math {
    class CalculatorLogger : public Calculator {
        std::unique_ptr<Calculator> calculator;

    public:
        explicit CalculatorLogger(std::unique_ptr<Calculator> calculator) : calculator(std::move(calculator)) {}

        auto add(double a, double b) -> double override {
            std::cout << "Add wurde gerufen" << std::endl;
            return calculator->add(a,b);
        }

        auto sub(double a, double b) -> double override {
            return calculator->sub(a,b);
        }

    };
}
