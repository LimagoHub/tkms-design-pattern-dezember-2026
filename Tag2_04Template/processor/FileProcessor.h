//
// Created by JoachimWagner on 08.12.2026.
//

#pragma once
#include <fstream>
#include <functional>
#include <iostream>
#include <string>
#include <vector>
#include "CharacterHandler.h"

namespace processor {
    class FileProcessor {

    public:
            FileProcessor() = default;
            auto addHandler(CharacterHandler &handler) -> void {
                handlers.push_back(std::ref(handler));
            }

            auto run(const std::string &filename) -> void {
                std::fstream fin(filename, std::ios::in);
                if (!fin.is_open()) {
                    std::cout << "Fehler beim Oeffnen von " << filename << std::endl;
                    return;
                }
                init();
                int ch;
                while (EOF != (ch = fin.get())) {
                    process((char) ch);
                }
                dispose();
                fin.close();
            }



        private:
            std::vector<std::reference_wrapper<CharacterHandler>> handlers;

            auto init() -> void {
                for (auto &handler : handlers) {
                    handler.get().init();
                }
            }

            auto process(char c)->void{
                for (auto &handler : handlers) {
                    handler.get().process(c);
                }
            }

            auto dispose() -> void {
                for (auto &handler : handlers) {
                    handler.get().dispose();
                }
            }

    };
} // processor
