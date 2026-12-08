#pragma once


#include <memory>
#include <ostream>
#include <string>


#include "SchweineMemento.h"
#include "Tier.h"


class Schwein : public Tier {
public:
    explicit Schwein(const std::string &name) : name(name), gewicht(10) {}


    // Zustand sichern. Nach außen sieht man nur das leere Interface.
    auto getMemento() const -> std::shared_ptr<SchweineMemento> {
        return std::make_shared<MySchweineMemento>(name, gewicht);
    }

    // Zustand wiederherstellen.
    auto setMemento(const std::shared_ptr<SchweineMemento> &memento) -> void {
        // Nur das Schwein kennt den konkreten Typ und kann das Memento "öffnen".
        auto myMemento = std::dynamic_pointer_cast<MySchweineMemento>(memento);
        if (!myMemento) {
            throw std::invalid_argument("Schwein::setMemento: ungültiges Memento");
        }
        setName(myMemento->getName());
        setGewicht(myMemento->getGewicht());
    }

    auto getName() const -> const std::string & { return name; }

    auto setName(const std::string &neuerName) -> void {
              // keine Änderung -> kein Ereignis

        name = neuerName;

    }

    auto getGewicht() const -> int { return gewicht; }

    auto fuettern() -> void {
        setGewicht(getGewicht() + 1);
    }

    friend auto operator<<(std::ostream &os, const Schwein &schwein) -> std::ostream & {
        return os << "Schwein name: " << schwein.name << " gewicht: " << schwein.gewicht;
    }



private:


    auto setGewicht(int neuesGewicht) -> void {

        gewicht = neuesGewicht;


    }



    std::string name;
    int gewicht;

    /**
    * Das echte Memento ist PRIVAT und im Schwein verschachtelt. Dadurch kann
    * kein fremder Code seinen Inhalt lesen oder verändern: Die Kapselung des
    * Schweins bleibt trotz Speichern und Wiederherstellen erhalten.
    * Die Felder sind const: Ein Memento ist ein unveränderlicher Schnappschuss.
    */
    class MySchweineMemento : public SchweineMemento {
    public:
        MySchweineMemento(const std::string &name, int gewicht) : name(name), gewicht(gewicht) {}

        auto getName() const -> const std::string & { return name; }
        auto getGewicht() const -> int { return gewicht; }

    private:
        const std::string name;
        const int gewicht;
    };
};
