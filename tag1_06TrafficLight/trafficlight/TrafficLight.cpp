#include "TrafficLight.h"
#include "state/GreenState.h"
#include "state/OffState.h"
#include "state/RedState.h"

namespace trafficlight {

    TrafficLight::TrafficLight()
            : red(std::make_shared<state::RedState>(this)),
              green(std::make_shared<state::GreenState>(this)),
              off(std::make_shared<state::OffState>(this)),
              current(off) {   // Startzustand: ausgeschaltet
    }

    // Alle Operationen delegieren nur an den aktuellen Zustand.
    auto TrafficLight::getColor() -> std::string { return current->getColor(); }
    auto TrafficLight::nextColor() -> void { current->nextColor(); }
    auto TrafficLight::switchOff() -> void { current->switchOff(); }
    auto TrafficLight::switchOn() -> void { current->switchOn(); }

} // namespace trafficlight
