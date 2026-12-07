#pragma once

#include <string>
#include "AbstractTrafficLightColorState.h"

namespace trafficlight::state {

    class RedState : public AbstractTrafficLightColorState {
    public:
        using AbstractTrafficLightColorState::AbstractTrafficLightColorState;

        std::string getColor() override { return "RED"; }

        void nextColor() override {
            getTrafficLight()->current = getTrafficLight()->green;
        }
    };

} // namespace trafficlight::state
