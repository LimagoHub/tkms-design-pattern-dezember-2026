//
// Created by JoachimWagner on 08.12.2026.
//

#pragma once
#include "AbstractCommand.h"
#include "../math/Calculator.h"

namespace command {
    class ClearCommand: public AbstractCommand {
    protected:
        void doAction() override {
            Calc::getInstance()->clear();
        }
    };
} // command
