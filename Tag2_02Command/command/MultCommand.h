//
// Created by JoachimWagner on 08.12.2026.
//

#pragma once
#include <stdexcept>

#include "AbstractCommand.h"
#include "../math/Calculator.h"

namespace command {
    class MultCommand : public AbstractCommand {
    public:
        auto parse(const StringVector &tokens) -> void override {
            if (tokens.size() < 2) {
                throw std::invalid_argument("Mult braucht eine Zahl");
            }
            try {
                value = std::stod(tokens[1]);
            } catch (const std::invalid_argument &) {
                throw std::invalid_argument("Mult: '" + tokens[1] + "' ist keine Zahl");
            }
        }

    protected:
        auto doAction() -> void override {
            Calc::getInstance()->mult(value);
        }

    private:
        double value{0};
    };
} // command
