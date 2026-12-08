//
// Created by JoachimWagner on 01.12.2025.
//

#pragma once
#include<iostream>
#include "Calculator.h"

namespace math {

    class CalculatorImpl : public Calculator {
    public:

        
        auto add(double a, double b) -> double override {
            return a + b;
        }

        auto sub(double a, double b) -> double override {
            return add(a, -b);
        }
    };

} // math
