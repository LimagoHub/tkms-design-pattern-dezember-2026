//
// Created by JoachimWagner on 08.12.2026.
//

#pragma once
#include <iostream>
#include <memory>
#include <stack>
#include "Command.h"

namespace command {
    using CommandPointer = std::shared_ptr<Command>;


    class CommandHistory {
    public:
        auto add(const CommandPointer &command) -> void {
            if (command->isQuery()) return;                       // Abfragen gehören nicht in die Historie
            std::stack<CommandPointer>().swap(redoStack);   // Nach einer neuen Aktion ist Redo hinfällig
            undoStack.push(command);
        }

        auto undo() -> void {
            if (undoStack.empty()) {
                std::cout << "Can't undo" << std::endl;
                return;
            }
            const auto command = undoStack.top();
            undoStack.pop();
            command->undo();
            redoStack.push(command);
        }

        auto redo() -> void {
            if (redoStack.empty()) {
                std::cout << "Can't redo" << std::endl;
                return;
            }
            const auto command = redoStack.top();
            redoStack.pop();
            command->execute();   // führt den Befehl erneut aus (und sichert den alten Wert neu)
            undoStack.push(command);
        }

    private:
        std::stack<CommandPointer> undoStack;
        std::stack<CommandPointer> redoStack;

    };
} // command
