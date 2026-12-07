#pragma once

#include <memory>
#include <string>

namespace trafficlight::state {
    class GreenState;
    class RedState;
    class OffState;
    class AbstractTrafficLightColorState;
    class TrafficLightState;
}

namespace trafficlight {

    using TrafficLightStatePointer = std::shared_ptr<state::TrafficLightState>;

    /**
     * Der Kontext der Ampel. Die drei Zustände werden einmal angelegt und
     * wiederverwendet; "current" zeigt auf den aktiven.
     *
     * Zustandsdiagramm:
     *
     *         switchOn()          nextColor()
     *   Off ------------> Red <-------------> Green
     *    ^                 |                    |
     *    +---- switchOff() +--------------------+
     */
    class TrafficLight {
    public:
        TrafficLight();

        std::string getColor();
        void nextColor();
        void switchOn();
        void switchOff();

    private:
        const TrafficLightStatePointer red;
        const TrafficLightStatePointer green;
        const TrafficLightStatePointer off;

        TrafficLightStatePointer current;

        // "friend" wird nicht vererbt: Jede Klasse, die "current" und die
        // anderen Zustände setzen soll, muss einzeln genannt werden.
        friend class state::RedState;
        friend class state::GreenState;
        friend class state::OffState;
        friend class state::AbstractTrafficLightColorState;
    };

} // namespace trafficlight
