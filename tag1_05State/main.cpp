// State: Das Verhalten eines Objekts hängt von seinem Zustand ab.
// Jeder Zustand ist eine eigene Klasse, der Kontext delegiert nur.
//
//      changeToB()                 changeToA()
//   A ------------->  B        B ------------->  A
//   (A darf drucken)           (B darf drucken)

#include <iostream>
#include <stdexcept>
#include "Business.h"

auto main() -> int {
    try {
        Business business;

        business.drucken();      // Hier druckt A
        business.changeToB();
        business.drucken();      // Hier druckt B

        // In Zustand B ist changeToB() nicht erlaubt: StateB überschreibt es nicht,
        // also greift das Standardverhalten der Basisklasse und wirft.

        business.changeToB();
    } catch (const std::logic_error &e) {
        std::cout << "Fehler: " << e.what() << std::endl;
    }

    return 0;
}