#pragma once

#include "AbstractCounter.h"

namespace processor {

    // Zählt nur die Zeilenumbrüche.
    class LineCounter : public AbstractCounter {
    public:
        auto process(char c) -> void override {
            if (c == '\n') {
                incrementCounter();
            }
        }
    };

} // namespace processor
