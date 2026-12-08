//
// Created by JoachimWagner on 08.12.2026.
//

#pragma once
#include <iostream>
#include <memory>
#include "Command.h"

namespace command {
    using CommandPointer = std::shared_ptr<Command>;


    class CommandHistory {
    public:
        auto add(const CommandPointer &c) -> void {
            if (c->isQuery()) return;                       // Abfragen gehören nicht in die Historie
            std::stack<CommandPointer>().swap(redoStack);   // Nach einer neuen Aktion ist Redo hinfällig
        }

        auto undo() -> void {
            std::cout << "Can't undo" << std::endl;
        }

        auto redo() -> void {
            std::cout << "Can't redo" << std::endl;
        }

    private:
        std::stack<CommandPointer> undoStack;
        std::stack<CommandPointer> redoStack;

    };
} // command
