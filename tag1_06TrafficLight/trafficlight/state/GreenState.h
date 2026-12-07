#pragma once

#include <string>
#include "AbstractTrafficLightColorState.h"

namespace trafficlight::state {

    class GreenState : public AbstractTrafficLightColorState {
    public:
        using AbstractTrafficLightColorState::AbstractTrafficLightColorState;

        std::string getColor() override { return "GREEN"; }

        void nextColor() override {
            getTrafficLight()->current = getTrafficLight()->red;
        }
    };

} // namespace trafficlight::state
