#pragma once

#include <string>

namespace trafficlight::state {

    /// State-Interface der Ampel.
    class TrafficLightState {
    public:
        virtual ~TrafficLightState() = default;

        virtual auto getColor() -> std::string = 0;   // Fachlogik
        virtual auto nextColor() -> void = 0;         // Zustandswechsel Rot <-> Grün
        virtual auto switchOff() -> void = 0;         // Zustandswechsel -> Aus
        virtual auto switchOn() -> void = 0;          // Zustandswechsel Aus -> Rot
    };

} // namespace trafficlight::state
