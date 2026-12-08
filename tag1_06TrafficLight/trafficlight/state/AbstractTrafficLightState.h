#pragma once

#include <stdexcept>
#include <string>
#include "../TrafficLight.h"
#include "TrafficLightState.h"

namespace trafficlight::state {

    /**
     * Standardverhalten: Jede Operation ist unzulässig und wirft.
     * Die konkreten Zustände überschreiben nur, was in ihnen erlaubt ist.
     */
    class AbstractTrafficLightState : public TrafficLightState {
    public:
        explicit AbstractTrafficLightState(TrafficLight *trafficLight) : trafficLight_(trafficLight) {}

        auto getColor() -> std::string override {
            throw std::logic_error("Diese Funktion macht hier keinen Sinn.");
        }

        auto nextColor() -> void override {
            throw std::logic_error("Diese Funktion macht hier keinen Sinn.");
        }

        auto switchOff() -> void override {
            throw std::logic_error("Diese Funktion macht hier keinen Sinn.");
        }

        auto switchOn() -> void override {
            throw std::logic_error("Diese Funktion macht hier keinen Sinn.");
        }

    protected:
        auto getTrafficLight() const -> TrafficLight * { return trafficLight_; }

    private:
        TrafficLight *trafficLight_;   // Kontext, ohne Besitz
    };

} // namespace trafficlight::state
