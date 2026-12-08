//
// Created by JoachimWagner on 08.12.2026.
//

#pragma once
#include <memory>
#include "../math/Calculator.h"
#include "../math/CalculatorMemento.h"
#include "Command.h"
namespace command {

    using Calc = math::Calculator;
    using CalcMementoPointer = std::shared_ptr<math::CalculatorMemento>;


    class AbstractCommand:public Command {
    public:

        // Kann überschrieben werden
        auto parse(const StringVector &) -> void override {
            // Standard: Befehl ohne Parameter
        }

        auto execute() -> void final {
            memento = Calc::getInstance()->getMemento();   // Zustand VOR der Änderung sichern
            doAction();
        }

        auto undo() -> void final {
            Calc::getInstance()->setMemento(memento);
        }

        auto isQuery() -> bool final {
            return false;
        }
    protected:
        virtual auto doAction() -> void = 0;

    private:
        CalcMementoPointer memento;
    };
} // command
