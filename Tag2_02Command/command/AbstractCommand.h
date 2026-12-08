//
// Created by JoachimWagner on 08.12.2026.
//

#pragma once
#include <memory>
#include "../math/Calculator.h"
#include "Command.h"
namespace command {

    using Calc = math::Calculator;


    class AbstractCommand:public Command {
    public:

        // Kann überschrieben werden
        auto parse(const StringVector &) -> void override {
            // Standard: Befehl ohne Parameter
        }

        auto execute() -> void final {
            oldValue = Calc::getInstance()->getMemory();   // Zustand VOR der Änderung sichern
            doAction();
        }

        auto undo() -> void final {
            math::Calculator::getInstance()->setMemory(oldValue);
        }

        auto isQuery() -> bool final {
            return false;
        }
    protected:
        virtual void doAction() = 0;

    private:
        double oldValue{0.0};
    };
} // command
