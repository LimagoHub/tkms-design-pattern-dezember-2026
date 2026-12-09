//
// Created by JoachimWagner on 09.12.2026.
//

#pragma once
#include <cstddef>
#include <iostream>
#include <iterator>
#include <memory>
#include <ostream>
#include <string>
#include <vector>
#include "visitor/konto_visitor.h"

namespace composite {

    class AbstractBankNode  : public std::enable_shared_from_this<AbstractBankNode> {
    public:
        using AbstractNodeShared = std::shared_ptr<AbstractBankNode>;
        using AbstractNodeWeak = std::weak_ptr<AbstractBankNode>;
        using Children = std::vector<AbstractNodeShared>;
        using Visitor = visitor::konto_visitor;

        explicit AbstractBankNode(const std::string &name = "undef") : name_(name) {}

        // Knoten werden nur über shared_ptr weitergegeben, nie kopiert.
        AbstractBankNode(const AbstractBankNode &other) = delete;
        AbstractBankNode(AbstractBankNode &&other) = delete;
        auto operator=(const AbstractBankNode &other) -> AbstractBankNode & = delete;
        auto operator=(AbstractBankNode &&other) -> AbstractBankNode & = delete;
        virtual ~AbstractBankNode() = default;

        /**
         * Iterator: Tiefendurchlauf in Pre-order (erst der Knoten, dann seine
         * Kinder von links nach rechts). Er läuft nur durch den Teilbaum, bei dem
         * er gestartet wurde, und endet dort.
         *
         * Er hat keinen Stack, sondern findet den Weg über die Eltern-Zeiger:
         *   1. Hat der aktuelle Knoten Kinder?       -> zum ersten Kind (eine Ebene tiefer)
         *   2. Sonst: Gibt es ein nächstes Geschwister? -> dorthin
         *   3. Sonst: eine Ebene hoch und ab 2 wiederholen
         *   4. Oben am Startknoten angekommen        -> Ende
         * "depth" zählt die Ebene relativ zum Startknoten (0 = Startknoten).
         *
         * Beispiel (Baum aus main.cpp, Start bei Root):
         *   Root -> E1 -> E2 -> E2_1 -> E2_2 -> E3 -> E3_1 -> E3_2 -> E3_3 -> Ende
         * Nach E2_2 (kein Kind, kein Geschwister) geht es hoch zu E2 und von dort
         * zum Geschwister E3. Nach E3_3 geht es hoch zu E3 und zu Root (depth 0): Ende.
         *
         * Zustand des Iterators:
         *   current_node  der Knoten, auf dem er steht (nullptr = Ende)
         *   depth         Ebene relativ zum Startknoten (-1 = Ende)
         *   parent_node   Hilfsvariable für den laufenden ++-Schritt
         *
         * Hinweise:
         *   - Der Baum darf während des Durchlaufs nicht verändert werden.
         *   - Pro Schritt wird das nächste Geschwister linear gesucht
         *     (find_next_sibling), bei sehr vielen Kindern pro Gruppe ist das langsam.
         *   - Es gibt nur diesen veränderbaren Iterator, keinen const_iterator.
         */
        struct Iterator {
            // Die fünf Aliase, die STL-Algorithmen über std::iterator_traits lesen.
            // Forward: nur vorwärts, mehrfach durchlaufbar.
            using iterator_category = std::forward_iterator_tag;
            using difference_type = std::ptrdiff_t;
            using value_type = AbstractBankNode;
            using pointer = AbstractNodeShared;
            using reference = AbstractBankNode &;

            // Zugleich Standardkonstruktor (ptr = nullptr, wie ihn ein Forward-Iterator
            // braucht) und Startpunkt: begin() übergibt den Knoten, bei dem es losgeht.
            // Ein Iterator ohne Knoten ist sofort der End-Iterator.
            Iterator(pointer ptr = nullptr) : current_node(ptr) {
                if (current_node == nullptr) {
                    the_end();
                }
            }

            // Der Knoten, auf dem der Iterator steht (Konto oder KontoGruppe).
            auto operator*() -> reference { return *current_node; }
            // Liefert den shared_ptr, der selbst "->" kann: iter->getName() geht.
            auto operator->() -> pointer { return current_node; }

            // Prefix: zum nächsten Knoten in Pre-order. Am Ende bleibt er am Ende.
            auto operator++() -> Iterator & {
                if (!is_end()) {
                    get_next_child();
                }
                return *this;
            }

            // Postfix: liefert den alten Stand (Kopie), schaltet aber weiter.
            // Das Dummy-"int" unterscheidet nur von der Prefix-Form.
            auto operator++(int) -> Iterator {
                Iterator tmp = *this;
                ++(*this);
                return tmp;
            }

            // Verglichen wird nur der aktuelle Knoten, nicht die Ebene. Am Ende ist er
            // nullptr, deshalb ist "iter != end()" die Schleifenbedingung.
            friend auto operator==(const Iterator &a, const Iterator &b) -> bool { return a.current_node == b.current_node; }
            friend auto operator!=(const Iterator &a, const Iterator &b) -> bool { return a.current_node != b.current_node; }

        private:
            // Zustand "Ende" = kein aktueller Knoten.
            [[nodiscard]] auto is_end() const -> bool {
                return current_node == nullptr;
            }

            // Der End-Iterator ist ein Iterator ohne aktuellen Knoten.
            auto the_end() -> void {
                depth = -1;
                current_node = nullptr;
            }

            // Eine Ebene nach oben. Gibt false zurück, wenn dabei der Startknoten verlassen wird.
            // depth 0 heißt: Wir sind wieder am Startknoten. Seine Geschwister gehören nicht
            // mehr zum Teilbaum, deshalb ist der Durchlauf zu Ende (the_end).
            [[nodiscard]] auto go_up_to(pointer ptr) -> bool {
                current_node = ptr;
                if (--depth <= 0) {
                    the_end();
                    return false;
                }
                return true;
            }

            // Eine Ebene nach unten (zum Kind): depth wächst um 1.
            auto go_down_to(pointer ptr) -> void {
                current_node = ptr;
                ++depth;
            }

            // Holt das Elternteil in parent_node. Es steckt in einem weak_ptr, lock() liefert
            // nullptr, wenn es nicht mehr existiert (oder nie gesetzt wurde).
            [[nodiscard]] auto get_parent() -> bool {
                parent_node = current_node->getParent().lock();
                return parent_node != nullptr;
            }

            // Springt zum ersten Kind von parent_node. Hier ist parent_node der aktuelle Knoten,
            // dessen Kinder betrachtet werden. Blätter liefern eine leere Kinderliste.
            [[nodiscard]] auto get_first_child_of_parent() -> bool {
                const auto &children = parent_node->getChildren();
                if (!children.empty()) {
                    go_down_to(children[0]);
                    return true;
                }
                return false;
            }

            // Sucht den aktuellen Knoten in der Kinderliste von parent_node und nimmt den darauf
            // folgenden. Ist der aktuelle Knoten der letzte in der Liste, gibt es keins: false.
            [[nodiscard]] auto find_next_sibling() -> bool {
                const auto &children = parent_node->getChildren();
                bool found{false};
                for (auto &child : children) {
                    if (found) {
                        current_node = child;   // gleiche Ebene, depth bleibt
                        return true;
                    }
                    found = (child == current_node);
                }
                return false;
            }

            // Nächstes Geschwister des aktuellen Knotens, soweit es noch im Teilbaum liegt.
            [[nodiscard]] auto get_next_sibling() -> bool {
                if (depth > 0) {   // am Startknoten (depth 0) gibt es keine Geschwister: dort ist Schluss
                    if (get_parent()) {
                        if (find_next_sibling()) {
                            return true;
                        }
                    }
                }
                return false;
            }

            // Der Schritt von ++: Kind, sonst Geschwister, sonst hoch und erneut Geschwister.
            // Die Schleife steigt so lange auf, bis es ein Geschwister gibt oder der
            // Startknoten erreicht ist (go_up_to liefert dann false).
            auto get_next_child() -> void {
                parent_node = current_node;
                if (!get_first_child_of_parent()) {      // 1. kein Kind
                    while (!get_next_sibling()) {         // 2. kein nächstes Geschwister ...
                        if (!go_up_to(parent_node)) {     // 3. ... also hoch; oben angekommen?
                            the_end();                    // 4. fertig
                            break;
                        }
                    }
                }
            }

            int depth{0};          // Ebene relativ zum Startknoten, -1 = Ende
            pointer current_node;  // hält den Knoten am Leben, solange der Iterator auf ihn zeigt
            pointer parent_node;   // Arbeitsvariable für den ++-Schritt
        };

        // Start beim Knoten selbst (Pre-order). Er muss in einem shared_ptr liegen,
        // sonst wirft shared_from_this() std::bad_weak_ptr. Ein Konto liefert nur sich selbst.
        auto begin() -> Iterator { return Iterator(shared_from_this()); }
        // Wächterwert: Iterator ohne Knoten. Es gibt keinen echten Knoten "hinter dem letzten".
        auto end() -> Iterator { return Iterator(); }

        auto getName() const -> const std::string & { return name_; }
        auto setName(const std::string &name) -> void { name_ = name; }

        // Das Elternteil ist ein weak_ptr: Der Elternknoten besitzt die Kinder (shared_ptr),
        // das Kind besitzt den Elternknoten nicht. Mit zwei shared_ptr hielten sich beide
        // gegenseitig am Leben, und der Baum würde nie freigegeben.
        auto getParent() const -> const AbstractNodeWeak & { return parent_; }
        auto setParent(const AbstractNodeWeak &parent) -> void { parent_ = parent; }

        virtual auto print(std::ostream &os) const -> void {
            os << std::string{"name: "} << this->getName();
        }

        friend auto operator<<(std::ostream &os, const AbstractBankNode &node) -> std::ostream & {
            node.print(os);
            return os;
        }

        // Gibt den Teilbaum ab diesem Knoten aus: mit dem Iterator, ohne Rekursion.
        auto ausgabe() -> void {
            for (auto &knoten : *this) {
                std::cout << knoten << std::endl;
            }
        }

        // Vorher: rekursiv über getChildren()
        // auto ausgabe() const -> void {
        //     std::cout << *this << std::endl;
        //     for (const auto &child : this->getChildren()) {
        //         child->ausgabe();
        //     }
        // }

        // Ein Blatt hat keine Kinder und liefert deshalb eine leere Liste. So kann
        // man bei jedem Knoten ohne Typprüfung nach den Kindern fragen.
        virtual auto getChildren() const -> const Children & {
            static Children dummy{};
            return dummy;
        }

        // Iterator + Visitor: Der Visitor besucht jeden Knoten des Teilbaums.
        // init() läuft einmal vor dem ersten Knoten, dispose() einmal nach dem letzten.
        auto iterate(Visitor &visitor) -> void {
            visitor.init();
            for (auto &item : *this) {
                item.accept(visitor);
            }
            visitor.dispose();
        }

        // Double Dispatch: Jede konkrete Klasse ruft visitor.visit(*this) auf. Erst dort
        // ist der Typ (Konto oder KontoGruppe) bekannt und die passende Überladung wird gewählt.
        virtual auto accept(Visitor &visitor) -> void = 0;

    private:
        std::string name_;
        AbstractNodeWeak parent_;
    };

} // namespace composite
