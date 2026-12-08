//
// Created by JoachimWagner on 08.12.2026.
//

#pragma once
#include <iostream>
#include <memory>

namespace math {
    class Calculator {

        public:
        [[nodiscard]] static std::shared_ptr<Calculator> getInstance() {
            // new statt make_shared: Der Konstruktor ist privat.
            static std::shared_ptr<Calculator> instance{new Calculator{}};
            return instance;
        }

        // --- Fachlogik -------------------------------------------------------
        void setMemory(double value) { memory = value; } // Boese!!!
        double getMemory() const { return memory; }
        void print() const { std::cout << memory << std::endl; }
        void clear() { memory = 0; }
        void add(double value) { memory += value; }
        void sub(double value) { memory -= value; }
        void mult(double value) { memory *= value; }
        void div(double value) {
            if (value == 0) {
                throw std::domain_error("Calculator::div: Division durch 0");
            }
            memory /= value;
        }

    private:
        Calculator() = default;
        double memory{0};
    };
} // math
