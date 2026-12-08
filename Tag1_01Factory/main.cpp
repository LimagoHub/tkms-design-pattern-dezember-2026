// Factory: Objekterzeugung an einer Stelle bündeln.
// Der Client bekommt ein fertiges Objekt und kennt die konkreten Klassen nicht.

#include <iostream>
#include "client/Client.h"
#include "math/CalculatorFactory.h"

using math::CalculatorFactory;

auto main() -> int {
    // 1. Standard: nackter Rechner (alle Optionen aus).
    std::cout << "--- Standard ---\n";
    client::Client plain{CalculatorFactory::create()};
    plain.go();

    // 2. Nur Logging.
    std::cout << "\n--- Nur Logging ---\n";
    CalculatorFactory::Options loggingOnly;
    loggingOnly.logging = true;
    client::Client logged{CalculatorFactory::create(loggingOnly)};
    logged.go();

    // 3. Gleiche Fabrik, andere Konfiguration: Logging und Secure.
    std::cout << "\n--- Logging + Secure ---\n";
    CalculatorFactory::Options full;
    full.logging = true;
    full.secure = true;
    client::Client secured{CalculatorFactory::create(full)};
    secured.go();
    return 0;
}
