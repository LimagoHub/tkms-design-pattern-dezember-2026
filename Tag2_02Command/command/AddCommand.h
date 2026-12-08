//
// Created by JoachimWagner on 08.12.2026.
//

#pragma once
#include <stdexcept>

#include "Command.h"
#include "../math/Calculator.h"

namespace command {
    class AddCommand : public Command{
        public:
        auto parse(const StringVector &tokens) -> void override {
            if (tokens.size() < 2) {
                throw std::invalid_argument("Add braucht eine Zahl");
            }
            try {
                value = std::stod(tokens[1]);
            } catch (const std::invalid_argument &) {
                throw std::invalid_argument("Add: '" + tokens[1] + "' ist keine Zahl");
            }
        }

        auto execute() -> void override {
            math::Calculator::getInstance()->add(value);
        }

        auto undo() -> void override {
            math::Calculator::getInstance()->sub(value);
        }

        auto isQuery() -> bool override {
            return false;
        }

        private:
            double value;
    };
} // command
