//
// Created by JoachimWagner on 07.12.2026.
//

#pragma once
#include <iostream>
#include <memory>

#include "math/Calculator.h"


class Client {
    std::unique_ptr<math::Calculator> calculator;
    public:
        explicit Client(std::unique_ptr<math::Calculator> calculator) : calculator(std::move(calculator)) {}
        auto go() -> void {


            std::cout << calculator->add(1, 2) << std::endl;
        }
};
