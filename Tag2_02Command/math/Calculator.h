//
// Created by JoachimWagner on 08.12.2026.
//

#pragma once
#include <iostream>
#include <memory>
#include <stdexcept>
#include "CalculatorMemento.h"

namespace math {
    class Calculator {

        public:
        [[nodiscard]] static std::shared_ptr<Calculator> getInstance() {
            // new statt make_shared: Der Konstruktor ist privat.
            static std::shared_ptr<Calculator> instance{new Calculator{}};
            return instance;
        }

        // --- Memento ---------------------------------------------------------
        std::shared_ptr<CalculatorMemento> getMemento() const {
            return std::make_shared<MyCalculatorMemento>(memory);
        }

        void setMemento(const std::shared_ptr<CalculatorMemento> &memento) {
            // Der Cast liefert nullptr, wenn kein Memento dieses Rechners übergeben wurde.
            auto myMemento = std::dynamic_pointer_cast<MyCalculatorMemento>(memento);
            if (!myMemento) {
                throw std::invalid_argument("Calculator::setMemento: ungültiges Memento");
            }
            setMemory(myMemento->getMemory());
        }

        // --- Fachlogik -------------------------------------------------------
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

        void setMemory(double newMemory) { memory = newMemory; }

        /**
         * Das echte Memento ist PRIVAT und im Calculator verschachtelt.
         * Nur er kann es lesen. Alle anderen sehen nur CalculatorMemento.
         * So bleibt die Kapselung erhalten.
         */
        class MyCalculatorMemento : public CalculatorMemento {
        public:
            explicit MyCalculatorMemento(double memory) : memory(memory) {}
            double getMemory() const { return memory; }

        private:
            const double memory;
        };

        double memory{0};
    };
} // math
