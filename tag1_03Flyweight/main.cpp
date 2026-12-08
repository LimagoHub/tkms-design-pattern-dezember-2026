// Flyweight: viele gleiche Objekte teilen sich eine Instanz.

#include <iostream>
#include <string>
#include <vector>
#include "AttributedCharacter.h"

auto main() -> int {
    // --- 1. Gleiche Kombination -> gleiches Objekt --------------------------
    auto a1 = AttributedCharacter::getInstance('A', false);
    auto a2 = AttributedCharacter::getInstance('A', false);
    auto a3 = AttributedCharacter::getInstance('A', true);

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
            document.push_back(AttributedCharacter::getInstance(text[i], bold));
        }
    }

    std::cout << "\nZeichen im Dokument:   " << document.size() << "\n";
    std::cout << "Objekte im Pool:       " << AttributedCharacter::pool_size() << "\n";

    // --- 3. Der Pool behält die Objekte -------------------------------------
    // Auch wenn nichts mehr den Text benutzt, bleiben die Objekte im Pool.
    // Für wenige, kleine Flyweights ist das ok. Wer es anders will:
    // siehe Tag1_03FlyweightWeakPtr.
    document.clear();
    a1.reset(); a2.reset(); a3.reset();
    std::cout << "Nach dem Aufräumen:    " << AttributedCharacter::pool_size() << "\n";
    return 0;
}
