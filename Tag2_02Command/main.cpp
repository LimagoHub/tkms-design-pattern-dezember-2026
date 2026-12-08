#include <iostream>
#include <memory>
#include "command/CommandFactory.h"
#include "command/Command.h"
using CommandPointer = std::shared_ptr<command::Command>;
int main() {
    std::string line;


    while (true) {
        try {
            std::cout << "#>";
            if (!std::getline(std::cin, line)) break;   // Ende der Eingabe (z. B. Strg+Z/Strg+D)

            if (line == "ende") break;

            CommandPointer command = command::CommandFactory::create(line);
            if (!command) {
                std::cout << "Unbekannter Befehl" << std::endl;
                continue;
            }
            command->execute();

        } catch (const std::exception &e) {
            std::cerr << "Fehler: " << e.what() << std::endl;
        }
    }

    return 0;
}
