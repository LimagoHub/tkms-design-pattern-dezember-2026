//
// Created by JoachimWagner on 07.12.2026.
//

#pragma once
#include <iostream>

#include "AbstractState.h"


class StateA:public AbstractState {
public:
    using AbstractState::AbstractState;
    auto drucken() -> void override {
        std::cout << "Hier druckt A" << std::endl;
    }
    auto changeToB() -> void override {
        getBusiness()->current = getBusiness()->stateB;
    }
};
