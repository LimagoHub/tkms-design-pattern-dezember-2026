//
// Created by JoachimWagner on 07.12.2026.
//

#pragma once
#include <iostream>

#include "AbstractState.h"


class StateB : public AbstractState{

public:
    using AbstractState::AbstractState;

    auto drucken() -> void override {
        std::cout << "Hier druckt B" << std::endl;
    }

    auto changeToA() -> void override {
        getBusiness()->current = getBusiness()->stateA;
    }
};
