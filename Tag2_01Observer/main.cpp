#include <iostream>
#include "tiere/Schwein.h"

class Metzger {
public:
    void schlachten(Tier *) {
        std::cout << "Messer wetz" << std::endl;
    }
};

template<class T>
class Spediteur {
public:
    void fahren(T *) {
        std::cout << "Wir fahren auf der Autobahn" << std::endl;
    }
};

int main() {
    Metzger metzger;
    Spediteur<Schwein> spediteur;
    Schwein piggy{"Miss piggy", 10};



    // 1. Lambda
    piggy.addPigTooFatListener([&metzger](Schwein *s) { metzger.schlachten(s); });

    // 2. std::bind auf eine Elementfunktion (ältere Schreibweise, gleiche Wirkung)
    piggy.addPigTooFatListener(std::bind(&Metzger::schlachten, &metzger, std::placeholders::_1));

    // 3. Lambda auf ein anderes Objekt
    piggy.addPigTooFatListener([&spediteur](Schwein *s) { spediteur.fahren(s); });

    // Das Schwein wiegt 10, die Grenze liegt bei 20. Beim 11. Füttern (Gewicht 21)
    // werden die drei "zu schwer"-Beobachter benachrichtigt.
    for (int i = 0; i < 11; ++i) {
        piggy.fuettern();
    }

    piggy.set_name("Babe");
    return 0;
}
