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
        [[nodiscard]] static auto getInstance() -> std::shared_ptr<Calculator> {
            // new statt make_shared: Der Konstruktor ist privat.
            static std::shared_ptr<Calculator> instance{new Calculator{}};
            return instance;
        }

        // --- Memento ---------------------------------------------------------
        auto getMemento() const -> std::shared_ptr<CalculatorMemento> {
            return std::make_shared<MyCalculatorMemento>(memory);
        }

        auto setMemento(const std::shared_ptr<CalculatorMemento> &memento) -> void {
            // Der Cast liefert nullptr, wenn kein Memento dieses Rechners übergeben wurde.
            auto myMemento = std::dynamic_pointer_cast<MyCalculatorMemento>(memento);
            if (!myMemento) {
                throw std::invalid_argument("Calculator::setMemento: ungültiges Memento");
            }
            setMemory(myMemento->getMemory());
        }

        // --- Fachlogik -------------------------------------------------------
        auto getMemory() const -> double { return memory; }
        auto print() const -> void { std::cout << memory << std::endl; }
        auto clear() -> void { memory = 0; }
        auto add(double value) -> void { memory += value; }
        auto sub(double value) -> void { memory -= value; }
        auto mult(double value) -> void { memory *= value; }
        auto div(double value) -> void {
            if (value == 0) {
                throw std::domain_error("Calculator::div: Division durch 0");
            }
            memory /= value;
        }

    private:
        Calculator() = default;

        auto setMemory(double newMemory) -> void { memory = newMemory; }

        /**
         * Das echte Memento ist PRIVAT und im Calculator verschachtelt.
         * Nur er kann es lesen. Alle anderen sehen nur CalculatorMemento.
         * So bleibt die Kapselung erhalten.
         */
        class MyCalculatorMemento : public CalculatorMemento {
        public:
            explicit MyCalculatorMemento(double memory) : memory(memory) {}
            auto getMemory() const -> double { return memory; }

        private:
            const double memory;
        };

        double memory{0};
    };
} // math
