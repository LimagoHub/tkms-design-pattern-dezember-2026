#pragma once

#include <string>
#include "AbstractTrafficLightState.h"

namespace trafficlight::state {

    class GreenState : public AbstractTrafficLightState {
    public:
        using AbstractTrafficLightState::AbstractTrafficLightState;

        std::string getColor() override { return "GREEN"; }

        void nextColor() override {
            getTrafficLight()->current = getTrafficLight()->red;
        }
    };

} // namespace trafficlight::state
