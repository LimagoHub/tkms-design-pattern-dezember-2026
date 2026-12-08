#include <iostream>
#include "tiere/Schwein.h"
int main() {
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
