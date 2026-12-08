#include <iostream>
#include "tiere/Schwein.h"

class Metzger {
public:
    auto schlachten(Tier *) -> void {
        std::cout << "Messer wetz" << std::endl;
    }
};

template<class T>
class Spediteur {
public:
    auto fahren(T *) -> void {
        std::cout << "Wir fahren auf der Autobahn" << std::endl;
    }
};

auto main() -> int {
    Metzger metzger;
    Spediteur<Schwein> spediteur;
    Schwein piggy{"Miss piggy", 10};



    // 1. Lambda
    piggy.addPigTooFatListener([&metzger](Schwein *s) { metzger.schlachten(s); });

    // 2. std::bind auf eine Elementfunktion (ältere Schreibweise, gleiche Wirkung)
    piggy.addPigTooFatListener(std::bind(&Metzger::schlachten, &metzger, std::placeholders::_1));

    // 3. Lambda auf ein anderes Objekt
    piggy.addPigTooFatListener([&spediteur](Schwein *s) { spediteur.fahren(s); });


    // Generisches Ereignis: wird bei jeder Änderung von name/gewicht ausgelöst.
    // Das Ereignis liefert Sender, Eigenschaftsname sowie alten und neuen Wert.
    // Sender und Werte stecken in std::any: Der Beobachter muss wissen, welchen
    // Typ er zurückholt. Für "gewicht" ist das int, für "name" std::string.
    piggy.propertyChangedEvent.subscribe([](const PropertyChangedEventArgs &e) {
        const auto *schwein = std::any_cast<Schwein *>(e.sender);
        std::cout << schwein->get_name() << ": " << e.propertyName << " ";
        if (e.propertyName == "gewicht") {
            std::cout << std::any_cast<int>(e.oldValue) << " -> " << std::any_cast<int>(e.newValue);
        } else if (e.propertyName == "name") {
            std::cout << std::any_cast<std::string>(e.oldValue) << " -> " << std::any_cast<std::string>(e.newValue);
        }
        std::cout << std::endl;
    });

    // Das Schwein wiegt 10, die Grenze liegt bei 20. Beim 11. Füttern (Gewicht 21)
    // werden die drei "zu schwer"-Beobachter benachrichtigt.
    for (int i = 0; i < 11; ++i) {
        piggy.fuettern();
    }

    piggy.set_name("Babe");
    return 0;
}
