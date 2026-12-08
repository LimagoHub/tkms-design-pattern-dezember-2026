#pragma once

#include <map>
#include <memory>
#include <mutex>
#include <utility>

/**
 * Flyweight: Ein Zeichen mit Attribut "fett".
 *
 * Problem: Ein Text mit 1.000.000 Zeichen soll nicht 1.000.000 Objekte
 * halten, wenn es nur wenige verschiedene Kombinationen aus Zeichen und
 * Fettdruck gibt.
 *
 * Lösung: Gleiche Kombinationen teilen sich EIN Objekt.
 *  - intrinsischer Zustand (geteilt, unveränderlich): Zeichen, fett
 *  - extrinsischer Zustand (gehört dem Aufrufer): z. B. die Position im Text
 *    (hier der Index im Vektor, siehe main.cpp)
 *
 * Die Fabrik und der Pool stecken in derselben Klasse (get_instance).
 *
 * ERWEITERUNG gegenüber Tag1_03Flyweight: Der Pool hält nur weak_ptr. Die
 * Objekte gehören den Aufrufern, und ein Zeichen, das nirgends mehr benutzt
 * wird, wird freigegeben. Der Pool räumt sich so selbst auf.
 */
class AttributedCharacter {
public:
    using Pointer = std::shared_ptr<const AttributedCharacter>;

    // Einziger Weg an ein Objekt: Gibt es die Kombination schon, wird sie wiederverwendet.
    static auto get_instance(char c, bool bold) -> Pointer {
        std::lock_guard<std::mutex> lock(mutex());   // Pool ist von mehreren Threads nutzbar
        const Key key{c, bold};

        auto &slot = pool()[key];                    // legt bei Bedarf einen leeren Eintrag an
        if (Pointer existing = slot.lock()) {        // lebt das Objekt noch?
            return existing;
        }

        // new statt make_shared: Der Konstruktor ist privat, make_shared käme nicht heran.
        Pointer created{new AttributedCharacter{c, bold}};
        slot = created;                              // Pool speichert nur weak_ptr
        return created;
    }

    // Anzahl der aktuell lebenden, geteilten Objekte (zur Demonstration).
    static auto alive_count() -> std::size_t {
        std::lock_guard<std::mutex> lock(mutex());
        std::size_t n = 0;
        for (const auto &entry : pool()) {
            if (!entry.second.expired()) ++n;
        }
        return n;
    }

    // Unveränderlich und deshalb gefahrlos teilbar.
    auto getC() const -> char { return c_; }
    auto isBold() const -> bool { return bold_; }

    // Geteilte Objekte dürfen nicht kopiert oder verschoben werden.
    AttributedCharacter(const AttributedCharacter &) = delete;
    auto operator=(const AttributedCharacter &) -> AttributedCharacter & = delete;

private:
    using Key = std::pair<char, bool>;

    AttributedCharacter(char c, bool bold) : c_(c), bold_(bold) {}

    // Der Pool hält absichtlich nur weak_ptr: Wird ein Zeichen nirgends mehr
    // benutzt, wird es freigegeben (kein dauerhaft wachsender Speicher).
    // std::map statt linearer Suche: Zugriff in O(log n) statt O(n).
    static auto pool() -> std::map<Key, std::weak_ptr<const AttributedCharacter>> & {
        static std::map<Key, std::weak_ptr<const AttributedCharacter>> instance;
        return instance;
    }

    static auto mutex() -> std::mutex & {
        static std::mutex instance;
        return instance;
    }

    const char c_;
    const bool bold_;
};
