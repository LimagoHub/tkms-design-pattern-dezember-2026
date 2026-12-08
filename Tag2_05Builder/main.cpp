#include <iostream>
#include "Person.h"
int main() {
    auto person = Person::builder()
        .withAnrede("Frau")
        .withNachname("Musterfrau")
        .withOrt("Musterstadt").build();
    std::cout << *person << std::endl;
    return 0;
}
