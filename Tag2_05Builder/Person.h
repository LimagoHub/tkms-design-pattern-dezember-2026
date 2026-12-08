//
// Created by JoachimWagner on 08.12.2026.
//

#pragma once
#include <memory>
#include <ostream>
#include <string>
#include <string_view>


class Person {

    std::string id;     // im Beispiel unbenutzt, Platz für z. B. eine Datenbank-ID
    std::string anrede;
    std::string vorname;
    std::string nachname;
    std::string ort;
public:
    Person() = default;
    // Der lange Konstruktor bleibt bestehen. Gerade bei vier Strings ist leicht
    // die Reihenfolge zu verwechseln, das behebt der Builder.
    Person(const std::string &anrede, const std::string &vorname, const std::string &nachname, const std::string &ort)
            : anrede(anrede), vorname(vorname), nachname(nachname), ort(ort) {}

    auto getAnrede() const -> const std::string & { return anrede; }
    auto setAnrede(std::string_view anrede) -> void { Person::anrede = anrede; }

    auto getVorname() const -> const std::string & { return vorname; }
    auto setVorname(std::string_view vorname) -> void { Person::vorname = vorname; }

    auto getNachname() const -> const std::string & { return nachname; }
    auto setNachname(std::string_view nachname) -> void { Person::nachname = nachname; }

    auto getOrt() const -> const std::string & { return ort; }
    auto setOrt(std::string_view ort) -> void { Person::ort = ort; }

    friend auto operator<<(std::ostream &os, const Person &person) -> std::ostream & {
        os << "id: " << person.id << " anrede: " << person.anrede << " vorname: " << person.vorname
           << " nachname: " << person.nachname << " ort: " << person.ort;
        return os;
    }

    // Der Builder ist eine verschachtelte Klasse von Person: Er darf die Person
    // anlegen, und nur Person darf einen Builder erzeugen (privater Konstruktor
    // plus friend). Von außen führt der Weg über Person::builder().
    class PersonBuilder {
        std::shared_ptr<Person> person{new Person()};

        PersonBuilder() = default;
        friend Person;

    public:
        // Jede with-Methode liefert *this zurück. Das macht die Verkettung möglich.
        auto withVorname(std::string_view vorname) -> PersonBuilder & {
            person->setVorname(vorname);
            return *this;
        }
        auto withNachname(std::string_view nachname) -> PersonBuilder & {
            person->setNachname(nachname);
            return *this;
        }

        auto withAnrede(std::string_view anrede) -> PersonBuilder & {
            person->setAnrede(anrede);
            return *this;
        }

        auto withOrt(std::string_view ort) -> PersonBuilder & {
            person->setOrt(ort);
            return *this;
        }

        auto build() -> std::shared_ptr<Person> {
            // Hier ist der Platz für Prüfungen (z. B. "Nachname ist Pflicht"),
            // bevor das fertige Objekt herausgegeben wird.
            // Es wird eine Kopie herausgegeben: Würde der Builder sein eigenes Objekt
            // zurückgeben, veränderte jedes weitere with...() auch die schon gebaute Person.
            return std::make_shared<Person>(*person);
        }

    };
    static auto builder() -> PersonBuilder {
        return PersonBuilder{};
    }
};
