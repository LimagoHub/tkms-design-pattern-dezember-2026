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
    std::string TrafficLight::getColor() { return current->getColor(); }
    void TrafficLight::nextColor() { current->nextColor(); }
    void TrafficLight::switchOff() { current->switchOff(); }
    void TrafficLight::switchOn() { current->switchOn(); }

} // namespace trafficlight
