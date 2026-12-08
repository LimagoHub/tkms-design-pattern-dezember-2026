// Iterator: Elemente eines Containers durchlaufen, ohne seinen Aufbau zu kennen.

#include <algorithm>
#include <iostream>
#include <numeric>
#include "Integers.h"

// Mit einem const-Container wird der const_iterator benutzt (nur lesen).
auto summe(const Integers &integers) -> int {
    return std::accumulate(integers.begin(), integers.end(), 0);   // STL-Algorithmus
}

auto main() -> int {
    Integers integers;

    // 1. Range-for: schreibend (auto &)
    for (auto &i : integers) {
        i = 100;
    }

    // 2. Range-for: lesend (auto const &)
    for (auto const &i : integers) {
        std::cout << i << " ";
    }
    std::cout << "\n";

    // 3. Klassische Schleife mit Iterator: so übersetzt der Compiler Range-for
    for (auto iter = integers.begin(); iter != integers.end(); ++iter) {
        *iter += 1;
    }

    // 4. STL-Algorithmus: funktioniert, weil der Iterator die iterator_traits liefert
    std::for_each(integers.begin(), integers.end(), [](int value) {
        std::cout << value << " ";
    });
    std::cout << "\n";

    std::cout << "Summe: " << summe(integers) << "\n";   // 10 * 101 = 1010
    return 0;
}
