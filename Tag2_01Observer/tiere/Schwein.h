//
// Created by JoachimWagner on 08.12.2026.
//

#pragma once
#include <ostream>
#include <string>
#include <functional>
#include <vector>
#include "Tier.h"
#include "../propertychanged/PropertyChangedEvent.h"

class Schwein :public Tier{
public:
    Schwein(const std::string &name, int gewicht)
        : name(name),
          gewicht(gewicht) {
    }

    // Beobachter für das Ereignis "zu schwer" anmelden. Der Listener bekommt das Schwein.
    auto addPigTooFatListener(const std::function<void(Schwein *)> &listener) -> void {
        listeners.emplace_back(listener);
    }

    [[nodiscard]] auto get_name() const -> std::string {
        return name;
    }

    auto set_name(const std::string &name) -> void {
        if (name == this->name) return ;
        const std::string oldName = this->name;
        this->name = name;
        propertyChangedEvent.fire({this, "name", oldName, name});
    }

    [[nodiscard]] auto get_gewicht() const -> int {
        return gewicht;
    }

    auto fuettern() -> void {
        set_gewicht(get_gewicht() + 1);
    }

    friend auto operator<<(std::ostream &os, const Schwein &obj) -> std::ostream & {
        return os
               << "name: " << obj.name
               << " gewicht: " << obj.gewicht;
    }

    // Öffentlich, damit sich beliebige Beobachter anmelden können: schwein.propertyChangedEvent.subscribe(...)
    PropertyChangedEvent propertyChangedEvent;

private:
    static constexpr int MAX_WEIGHT = 20;

    std::vector<std::function<void(Schwein *)>> listeners;
    auto firePigTooFatEvent() -> void {
        for (const auto &listener : listeners) {
            listener(this);
        }
    }

    auto set_gewicht(int gewicht) -> void {
        if (gewicht == this->gewicht) return;
        int altesGewicht = this->gewicht;
        this->gewicht = gewicht;
        // Erst den Zustand ändern, dann benachrichtigen: Beobachter sehen
        // dadurch schon den neuen Wert.
        if (gewicht > MAX_WEIGHT) firePigTooFatEvent();
        // "this" ist hier ein Schwein*, so holt der Beobachter es mit any_cast<Schwein *> zurück.
        propertyChangedEvent.fire({this, "gewicht", altesGewicht, gewicht});

    }

    std::string name;
    int gewicht;
};
