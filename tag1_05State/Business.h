//
// Created by JoachimWagner on 07.12.2026.
//

#pragma once
#include <memory>
#include "state/State.h"

// Vorwärtsdeklarationen: Die Zustände kennen Business (include), Business kennt
// sie nur dem Namen nach. Die vollständige Definition steht in Business.cpp.
class StateA;
class StateB;

class Business {

public:
    Business();

    void drucken() { current->drucken(); }
    void changeToA() { current->changeToA(); }
    void changeToB() { current->changeToB(); }
private:
    const std::shared_ptr<State> stateA;
    const std::shared_ptr<State> stateB;
    std::shared_ptr<State> current;

    // Die Zustände dürfen "current" und die anderen Zustände direkt setzen,
    // ohne dass Business dafür öffentliche Setter anbieten muss.
    friend class StateA;
    friend class StateB;
};
