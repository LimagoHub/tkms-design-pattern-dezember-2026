//
// Created by JoachimWagner on 08.12.2026.
//

#pragma once
#include <ostream>
#include <string>
#include <functional>
#include <vector>
#include "Tier.h"

class Schwein :public Tier{
public:
    Schwein(const std::string &name, int gewicht)
        : name(name),
          gewicht(gewicht) {
    }

    // Beobachter für das Ereignis "zu schwer" anmelden. Der Listener bekommt das Schwein.
    void addPigTooFatListener(const std::function<void(Schwein *)> &listener) {
        listeners.emplace_back(listener);
    }

    [[nodiscard]] std::string get_name() const {
        return name;
    }

    void set_name(const std::string &name) {
        this->name = name;
    }

    [[nodiscard]] int get_gewicht() const {
        return gewicht;
    }

    void fuettern() {
        set_gewicht(get_gewicht() + 1);
    }

    friend std::ostream & operator<<(std::ostream &os, const Schwein &obj) {
        return os
               << "name: " << obj.name
               << " gewicht: " << obj.gewicht;
    }

private:
    static constexpr int MAX_WEIGHT = 20;

    std::vector<std::function<void(Schwein *)>> listeners;
    void firePigTooFatEvent() {
        for (const auto &listener : listeners) {
            listener(this);
        }
    }

    void set_gewicht(int gewicht) {
        if (gewicht == this->gewicht) return;
        this->gewicht = gewicht;
        // Erst den Zustand ändern, dann benachrichtigen: Beobachter sehen
        // dadurch schon den neuen Wert.
        if (gewicht > MAX_WEIGHT) firePigTooFatEvent();
    }

    std::string name;
    int gewicht;
};
