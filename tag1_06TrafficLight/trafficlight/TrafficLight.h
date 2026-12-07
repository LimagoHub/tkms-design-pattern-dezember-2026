#pragma once

#include <memory>
#include <string>

namespace trafficlight::state {
    class GreenState;
    class RedState;
    class TrafficLightState;
}

namespace trafficlight {

    using TrafficLightStatePointer = std::shared_ptr<state::TrafficLightState>;

    /**
     * Der Kontext der Ampel. Die Zustände werden einmal angelegt und
     * wiederverwendet; "current" zeigt auf den aktiven.
     *
     * Zustandsdiagramm (Zwischenstand, die Ampel läuft immer):
     *
     *            nextColor()
     *   Red <----------------> Green
     */
    class TrafficLight {
    public:
        TrafficLight();

        std::string getColor();
        void nextColor();

    private:
        const TrafficLightStatePointer red;
        const TrafficLightStatePointer green;

        TrafficLightStatePointer current;

        // "friend" wird nicht vererbt: Jede Klasse, die "current" und die
        // anderen Zustände setzen soll, muss einzeln genannt werden.
        friend class state::RedState;
        friend class state::GreenState;
    };

} // namespace trafficlight
