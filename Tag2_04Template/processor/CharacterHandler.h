#pragma once

namespace processor {

    /**
     * Schnittstelle für alles, was Zeichen verarbeitet.
     * Ablauf: einmal init(), dann process() für jedes Zeichen, am Ende dispose().
     */
    class CharacterHandler {
    public:
        CharacterHandler() = default;
        virtual ~CharacterHandler() = default;

        virtual auto init() -> void = 0;
        virtual auto process(char c) -> void = 0;
        virtual auto dispose() -> void = 0;
    };

} // namespace processor
