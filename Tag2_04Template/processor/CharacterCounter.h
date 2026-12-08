#pragma once

#include "AbstractCounter.h"

namespace processor {

    // Zählt jedes Zeichen.
    class CharacterCounter : public AbstractCounter {
    public:
        auto process(char /*c*/) -> void override {
            incrementCounter();
        }
    };

} // namespace processor
