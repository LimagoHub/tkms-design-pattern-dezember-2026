//
// Created by JoachimWagner on 08.12.2026.
//

#pragma once
#include <memory>
#include <regex>
#include <string>
#include <vector>

#include "Command.h"
#include "AddCommand.h"
#include "ClearCommand.h"
#include "SubCommand.h"
#include "MultCommand.h"
#include "DivCommand.h"
#include "PrintCommand.h"

namespace command {

    class CommandFactory {
    public:
        using CommandPointer = std::shared_ptr<Command>;
        using StringVector = std::vector<std::string>;

        static auto create(const std::string &line) -> CommandPointer {
            const StringVector tokens = tokenizeLine(line);
            if (tokens.empty()) return nullptr;
            CommandPointer result = nullptr;
            if (tokens[0] == "Add") {
                result = std::make_shared<AddCommand>();
            } else if (tokens[0] == "Sub") {
                result = std::make_shared<SubCommand>();
            } else if (tokens[0] == "Mult") {
                result = std::make_shared<MultCommand>();
            } else if (tokens[0] == "Div") {
                result = std::make_shared<DivCommand>();
            } else if (tokens[0] == "Print") {
                result = std::make_shared<PrintCommand>();
            }else if (tokens[0] == "Clear") {
                result = std::make_shared<ClearCommand>();
            }
            if (result) result->parse(tokens);
            return result;
        }


    private:
        static auto tokenizeLine(const std::string &line) -> StringVector {
            const auto regex = std::regex{R"(\s+)"};   // an Leerzeichen trennen
            return StringVector(
                    std::sregex_token_iterator{line.begin(), line.end(), regex, -1},
                    std::sregex_token_iterator{});
        }

    };
} // command
