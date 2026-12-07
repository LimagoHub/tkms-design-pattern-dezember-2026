#pragma once

#include <string>

namespace trafficlight::state {

    /// State-Interface der Ampel.
    class TrafficLightState {
    public:
        virtual ~TrafficLightState() = default;

        virtual std::string getColor() = 0;   // Fachlogik
        virtual void nextColor() = 0;         // Zustandswechsel Rot <-> Grün
        virtual void switchOff() = 0;         // Zustandswechsel -> Aus
        virtual void switchOn() = 0;          // Zustandswechsel Aus -> Rot
    };

} // namespace trafficlight::state
