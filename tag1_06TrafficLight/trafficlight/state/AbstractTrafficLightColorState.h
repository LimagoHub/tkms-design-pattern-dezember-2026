#pragma once

#include "AbstractTrafficLightState.h"

namespace trafficlight::state {

    /**
     * Gemeinsames Verhalten der Farbzustände Rot und Grün:
     * Beide können ausgeschaltet werden. Das steht deshalb einmal hier
     * statt doppelt in RedState und GreenState.
     */
    class AbstractTrafficLightColorState : public AbstractTrafficLightState {
    public:
        using AbstractTrafficLightState::AbstractTrafficLightState;

        auto switchOff() -> void override {
            getTrafficLight()->current = getTrafficLight()->off;
        }
    };

} // namespace trafficlight::state
