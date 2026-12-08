#pragma once

#include <string>
#include "AbstractTrafficLightColorState.h"

namespace trafficlight::state {

    class RedState : public AbstractTrafficLightColorState {
    public:
        using AbstractTrafficLightColorState::AbstractTrafficLightColorState;

        auto getColor() -> std::string override { return "RED"; }

        auto nextColor() -> void override {
            getTrafficLight()->current = getTrafficLight()->green;
        }
    };

} // namespace trafficlight::state
