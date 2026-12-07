//
// Created by JoachimWagner on 07.12.2026.
//

#pragma once
#include <map>
#include <memory>
#include <mutex>


class AttributedCharacter {
public:
    using Pointer = std::shared_ptr<const AttributedCharacter>;


    static Pointer getInstance(char c, bool bold) {
        std::lock_guard<std::mutex> lock(mutex());   // Pool ist von mehreren Threads nutzbar
        const Key key{c, bold};
        auto it = pool().find(key);
        if (it != pool().end()) {
            return it->second;                       // vorhanden: wiederverwenden
        }
        // new statt make_shared: Der Konstruktor ist privat, make_shared käme nicht heran.
        Pointer created{new AttributedCharacter{c, bold}};
        pool().emplace(key, created);                // Schlüssel -> Objekt merken
        return created;
    }

        // Unveränderlich und deshalb gefahrlos teilbar.
        char getC() const { return c_; }
        bool isBold() const { return bold_; }

        // Anzahl der Objekte im Pool (zur Demonstration).
        static std::size_t pool_size() {
            std::lock_guard<std::mutex> lock(mutex());
            return pool().size();
        }
    private:

        using Key = std::pair<char, bool>;

        const char c_;
        const bool bold_;

        AttributedCharacter(char c, bool bold) : c_(c), bold_(bold) {}


    // Der Pool hält die Objekte mit shared_ptr: Sie leben so lange wie das
    // Programm, auch wenn kein Text sie mehr benutzt.
    // std::map statt linearer Suche: Zugriff in O(log n) statt O(n).
    static std::map<Key, Pointer> &pool() {
            static std::map<Key, Pointer> instance;
            return instance;
        }

    static std::mutex &mutex() {
            static std::mutex instance;
            return instance;
        }
};
