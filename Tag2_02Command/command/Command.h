//
// Created by JoachimWagner on 08.12.2026.
//

#pragma once
#include <string>
#include <vector>

namespace command {
    class Command {
    public:
        using StringVector = std::vector<std::string>;

        virtual ~Command() = default;

        virtual auto parse(const StringVector &tokens) -> void = 0;
        virtual auto execute() -> void = 0;// Parameter aus der Eingabe lesen
        virtual auto undo() -> void = 0;
        virtual auto isQuery() -> bool = 0;
    };
} // command
