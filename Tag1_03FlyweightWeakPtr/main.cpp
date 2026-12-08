// Flyweight, Erweiterung: Der Pool hält nur weak_ptr und räumt sich selbst auf.

#include <iostream>
#include <string>
#include <vector>
#include "AttributedCharacter.h"

auto main() -> int {
    // --- 1. Gleiche Kombination -> gleiches Objekt --------------------------
    auto a1 = AttributedCharacter::get_instance('A', false);
    auto a2 = AttributedCharacter::get_instance('A', false);
    auto a3 = AttributedCharacter::get_instance('A', true);

    std::cout << std::boolalpha;
    std::cout << "a1 == a2 (gleiches Zeichen, gleiche Attribute): " << (a1 == a2) << "\n";  // true
    std::cout << "a1 == a3 (gleiches Zeichen, anderer Fettdruck): " << (a1 == a3) << "\n";  // false

    // --- 2. Ein langer Text braucht nur wenige Objekte ---------------------
    // Die Position im Text ist der Index im Vektor (extrinsischer Zustand):
    // Sie steckt NICHT im Flyweight, sonst wäre es nicht teilbar.
    const std::string text = "Hallo Welt, Hallo Flyweight!";
    std::vector<AttributedCharacter::Pointer> document;
    for (int round = 0; round < 1000; ++round) {
        for (std::size_t i = 0; i < text.size(); ++i) {
            const bool bold = (i % 2 == 0);          // jedes zweite Zeichen fett
            document.push_back(AttributedCharacter::get_instance(text[i], bold));
        }
    }

    std::cout << "\nZeichen im Dokument:   " << document.size() << "\n";
    std::cout << "Geteilte Objekte:      " << AttributedCharacter::alive_count() << "\n";

    // --- 3. Nicht mehr benutzte Flyweights werden freigegeben ---------------
    document.clear();
    a1.reset(); a2.reset(); a3.reset();
    std::cout << "Nach dem Aufräumen:    " << AttributedCharacter::alive_count() << "\n";   // 0
    return 0;
}
