//
// Created by JoachimWagner on 08.12.2026.
//

#pragma once
#include "AbstractQuery.h"

namespace command {
    class PrintCommand: public AbstractQuery {
    public:
        auto execute() -> void override {
            Calc::getInstance()->print();
        }
    };
} // command
