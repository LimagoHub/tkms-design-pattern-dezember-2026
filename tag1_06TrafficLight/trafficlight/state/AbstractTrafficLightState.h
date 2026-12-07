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

        std::string getColor() override {
            throw std::logic_error("Diese Funktion macht hier keinen Sinn.");
        }

        void nextColor() override {
            throw std::logic_error("Diese Funktion macht hier keinen Sinn.");
        }

        void switchOff() override {
            throw std::logic_error("Diese Funktion macht hier keinen Sinn.");
        }

        void switchOn() override {
            throw std::logic_error("Diese Funktion macht hier keinen Sinn.");
        }

    protected:
        TrafficLight *getTrafficLight() const { return trafficLight_; }

    private:
        TrafficLight *trafficLight_;   // Kontext, ohne Besitz
    };

} // namespace trafficlight::state
