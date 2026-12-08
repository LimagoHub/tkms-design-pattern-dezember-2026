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
    std::shared_ptr<SchweineMemento> getMemento() const {
        return std::make_shared<MySchweineMemento>(name, gewicht);
    }

    // Zustand wiederherstellen.
    void setMemento(const std::shared_ptr<SchweineMemento> &memento) {
        // Nur das Schwein kennt den konkreten Typ und kann das Memento "öffnen".
        auto myMemento = std::dynamic_pointer_cast<MySchweineMemento>(memento);
        if (!myMemento) {
            throw std::invalid_argument("Schwein::setMemento: ungültiges Memento");
        }
        setName(myMemento->getName());
        setGewicht(myMemento->getGewicht());
    }

    const std::string &getName() const { return name; }

    void setName(const std::string &neuerName) {
              // keine Änderung -> kein Ereignis

        name = neuerName;

    }

    int getGewicht() const { return gewicht; }

    void fuettern() {
        setGewicht(getGewicht() + 1);
    }

    friend std::ostream &operator<<(std::ostream &os, const Schwein &schwein) {
        return os << "Schwein name: " << schwein.name << " gewicht: " << schwein.gewicht;
    }



private:


    void setGewicht(int neuesGewicht) {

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

        const std::string &getName() const { return name; }
        int getGewicht() const { return gewicht; }

    private:
        const std::string name;
        const int gewicht;
    };
};
