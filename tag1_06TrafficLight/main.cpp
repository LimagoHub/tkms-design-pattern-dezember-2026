// State am Beispiel einer Ampel: Aus -> Rot <-> Grün -> Aus.

#include <iostream>
#include <stdexcept>
#include "trafficlight/TrafficLight.h"

auto main() -> int {
    trafficlight::TrafficLight trafficLight;

    // Im Zustand "Aus" ist nextColor() nicht erlaubt.
    try {
        trafficLight.nextColor();
    } catch (const std::logic_error &e) {
        std::cout << "Aus: " << e.what() << std::endl;
    }

    trafficLight.switchOn();
    for (int i = 0; i < 5; ++i) {
        std::cout << trafficLight.getColor() << std::endl;
        trafficLight.nextColor();
    }

    trafficLight.switchOff();

    return 0;
}
