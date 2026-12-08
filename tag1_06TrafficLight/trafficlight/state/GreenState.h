#pragma once

#include <string>
#include "AbstractTrafficLightColorState.h"

namespace trafficlight::state {

    class GreenState : public AbstractTrafficLightColorState {
    public:
        using AbstractTrafficLightColorState::AbstractTrafficLightColorState;

        auto getColor() -> std::string override { return "GREEN"; }

        auto nextColor() -> void override {
            getTrafficLight()->current = getTrafficLight()->red;
        }
    };

} // namespace trafficlight::state
