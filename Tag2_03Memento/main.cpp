#include <iostream>
#include "tiere/Schwein.h"
auto main() -> int {
    Schwein s{"Miss piggy"};

    std::cout << s << std::endl;

    // Zustand speichern

    auto memento = s.getMemento();



    s.fuettern();
    std::cout << s << std::endl;

    // Zustand wieder herstellen

    s.setMemento(memento);

    std::cout << s << std::endl;
    return 0;
}
