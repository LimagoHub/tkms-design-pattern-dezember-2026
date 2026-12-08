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
        auto getName() const -> const std::string & { return name; }
        auto setName(const std::string &newName) -> void { name = newName; }

        virtual auto toString() const -> std::string {
            return "Name = " + getName();
        }

        friend auto operator<<(std::ostream &os, const AbstractMitarbeiter &mitarbeiter) -> std::ostream & {
            return os << mitarbeiter.toString();
        }

        // Einstiegspunkt für Visitors. Jede konkrete Klasse ruft visit(*this) auf.
        virtual auto accept(visitor::MitarbeiterVisitor &visitor) -> void = 0;

    protected:
        explicit AbstractMitarbeiter(const std::string &name) : name(name) {}
    private:
        std::string name;
    };
} // mitarbeiter
