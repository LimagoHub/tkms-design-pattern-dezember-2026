#pragma once

#include <stdexcept>
#include <string>
#include "../TrafficLight.h"
#include "TrafficLightState.h"

namespace trafficlight::state {

    /**
     * Standardverhalten: Jede Operation ist unzulässig und wirft.
     * Die konkreten Zustände überschreiben, was in ihnen erlaubt ist.
     * (Rot und Grün erlauben im Moment beides. Die Standardimplementierung
     * wird erst wichtig, wenn Zustände dazukommen, die nicht alles können.)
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

    protected:
        TrafficLight *getTrafficLight() const { return trafficLight_; }

    private:
        TrafficLight *trafficLight_;   // Kontext, ohne Besitz
    };

} // namespace trafficlight::state
