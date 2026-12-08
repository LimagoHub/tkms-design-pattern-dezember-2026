//
// Created by JoachimWagner on 08.12.2026.
//

#pragma once
#include <stdexcept>

#include "AbstractCommand.h"
#include "../math/Calculator.h"

namespace command {
    class AddCommand : public AbstractCommand{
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


        auto doAction() -> void override {
            Calc::getInstance()->add(value);
        }

        private:
            double value{0};
    };
} // command
