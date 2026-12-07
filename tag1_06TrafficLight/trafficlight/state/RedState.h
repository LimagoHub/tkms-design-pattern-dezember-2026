#pragma once

#include <string>
#include "AbstractTrafficLightState.h"

namespace trafficlight::state {

    class RedState : public AbstractTrafficLightState {
    public:
        using AbstractTrafficLightState::AbstractTrafficLightState;

        std::string getColor() override { return "RED"; }

        void nextColor() override {
            getTrafficLight()->current = getTrafficLight()->green;
        }
    };

} // namespace trafficlight::state
