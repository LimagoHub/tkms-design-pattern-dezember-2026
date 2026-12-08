//
// Created by JoachimWagner on 08.12.2026.
//

#pragma once
#include <stdexcept>

#include "Command.h"

namespace math {
    class Calculator;
}

/**
     * Basis für reine Abfragen (z. B. Print): Sie ändern nichts am Rechner.
     * Deshalb gibt es nichts rückgängig zu machen, und sie landen nicht in
     * der Historie.
     */
namespace command {

    using Calc = math::Calculator;
    class AbstractQuery :public Command{
    public:


        auto parse(const StringVector &) -> void override {/* nop */}

        auto undo() -> void final {
            throw std::logic_error{"Eine Abfrage kann nicht rückgängig gemacht werden"};
        }

        auto isQuery() -> bool final  {
            return true;
        }
    };
} // command
