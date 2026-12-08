#include <iostream>
#include <memory>
#include "command/CommandFactory.h"
#include "command/Command.h"
#include "command/CommandHistory.h"
using CommandPointer = std::shared_ptr<command::Command>;
auto main() -> int {
    std::string line;
    command::CommandHistory history;

    while (true) {
        try {
            std::cout << "#>";
            if (!std::getline(std::cin, line)) break;   // Ende der Eingabe (z. B. Strg+Z/Strg+D)

            if (line == "ende") break;

            if (line == "undo") {
                history.undo();
                continue;
            }

            if (line == "redo") {
                history.redo();
                continue;
            }

            CommandPointer command = command::CommandFactory::create(line);
            if (!command) {
                std::cout << "Unbekannter Befehl" << std::endl;
                continue;
            }
            command->execute();
            history.add(command);

        } catch (const std::exception &e) {
            std::cerr << "Fehler: " << e.what() << std::endl;
        }
    }

    return 0;
}
