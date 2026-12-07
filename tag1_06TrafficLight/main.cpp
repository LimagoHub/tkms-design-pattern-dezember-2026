// State am Beispiel einer Ampel, Zwischenstand: nur Rot <-> Grün.
// Aus-Zustand und gemeinsame Basis der Farbzustände folgen später.

#include <iostream>
#include "trafficlight/TrafficLight.h"

int main() {
    trafficlight::TrafficLight trafficLight;

    for (int i = 0; i < 5; ++i) {
        std::cout << trafficLight.getColor() << std::endl;
        trafficLight.nextColor();
    }
    return 0;
}
