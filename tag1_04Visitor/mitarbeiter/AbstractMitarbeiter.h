//
// Created by JoachimWagner on 07.12.2026.
//

#pragma once
#include <ostream>
#include <string>

namespace mitarbeiter {
    namespace visitor {
        class MitarbeiterVisitor;
    }

    class AbstractMitarbeiter {

    public:
        virtual ~AbstractMitarbeiter() = default;
        const std::string &getName() const { return name; }
        void setName(const std::string &newName) { name = newName; }

        virtual std::string toString() const {
            return "Name = " + getName();
        }

        friend std::ostream &operator<<(std::ostream &os, const AbstractMitarbeiter &mitarbeiter) {
            return os << mitarbeiter.toString();
        }

        // Einstiegspunkt für Visitors. Jede konkrete Klasse ruft visit(*this) auf.
        virtual void accept(visitor::MitarbeiterVisitor &visitor) = 0;

    protected:
        explicit AbstractMitarbeiter(const std::string &name) : name(name) {}
    private:
        std::string name;
    };
} // mitarbeiter
