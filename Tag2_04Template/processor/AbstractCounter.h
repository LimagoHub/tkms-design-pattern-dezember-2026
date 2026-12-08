#pragma once

#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <string>
#include <typeinfo>
#if defined(__GNUC__)
#include <cxxabi.h>   // GCC und Clang: abi::__cxa_demangle
#endif
#include "CharacterHandler.h"

namespace processor {

    /**
     * Template Method: Diese Klasse legt den Rahmen für alle Zähler fest.
     *  - init() und dispose() sind final: Zähler zurücksetzen und Ergebnis ausgeben
     *    laufen bei jedem Zähler gleich ab.
     *  - Die Unterklasse füllt nur den variablen Teil aus: process(), und darin
     *    entscheidet sie, wann incrementCounter() aufgerufen wird.
     */
    class AbstractCounter : public CharacterHandler {
    public:
        auto init() -> void final {
            counter = 0;
        }

        auto dispose() -> void final {
            // typeid(*this) liefert den Typ des tatsächlichen Objekts (wegen der
            // virtuellen Funktionen).
            std::cout << readableName(typeid(*this)) << ": " << counter << std::endl;
        }

    protected:
        auto incrementCounter() -> void {
            counter++;
        }

    private:
        // Das Aussehen von type_info::name() hängt vom Compiler ab:
        //  - MSVC liefert schon lesbaren Text ("class processor::LineCounter").
        //  - GCC und Clang liefern verschlüsselte Namen ("N9processor11LineCounterE").
        //    Dort macht abi::__cxa_demangle wieder Text daraus.
        // Welcher Fall gilt, entscheidet der Präprozessor über __GNUC__.
        static auto readableName(const std::type_info &type) -> std::string {
#if defined(__GNUC__)
            int status = 0;
            char *demangled = abi::__cxa_demangle(type.name(), nullptr, nullptr, &status);
            std::string result = (status == 0 && demangled) ? demangled : type.name();
            std::free(demangled);
            return result;
#else
            return type.name();
#endif
        }

        std::size_t counter{0};   // im Original nicht initialisiert
    };

} // namespace processor
