#pragma once

#include "AbstractTrafficLightState.h"

namespace trafficlight::state {

    /// Aus: erlaubt ist nur das Einschalten (Start bei Rot). Alles andere wirft.
    class OffState : public AbstractTrafficLightState {
    public:
        using AbstractTrafficLightState::AbstractTrafficLightState;

        auto switchOn() -> void override {
            getTrafficLight()->current = getTrafficLight()->red;
        }
    };

} // namespace trafficlight::state
