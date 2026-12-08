// Builder als Alternative zur Factory: gleiche Rechner, andere Art der Konfiguration.

#include <iostream>
#include "client/Client.h"
#include "math/CalculatorBuilder.h"

using math::CalculatorBuilder;

auto main() -> int {
    // 1. Standard: nackter Rechner.
    std::cout << "--- Standard ---\n";
    client::Client plain{CalculatorBuilder().build()};
    plain.go();

    // 2. Nur Logging.
    std::cout << "\n--- Nur Logging ---\n";
    client::Client logged{CalculatorBuilder().withLogging().build()};
    logged.go();

    // 3. Logging und Secure. Die Reihenfolge der with-Aufrufe spielt keine Rolle,
    //    die Kette wird im Builder immer gleich aufgebaut.
    std::cout << "\n--- Logging + Secure ---\n";
    client::Client secured{CalculatorBuilder().withSecure().withLogging().build()};
    secured.go();

    // 4. Ein Builder lässt sich weiterverwenden.
    std::cout << "\n--- Builder wiederverwendet ---\n";
    CalculatorBuilder builder;
    builder.withLogging();
    client::Client erster{builder.build()};
    builder.withSecure();
    client::Client zweiter{builder.build()};
    erster.go();
    zweiter.go();
    return 0;
}
