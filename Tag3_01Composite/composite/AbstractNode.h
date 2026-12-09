//
// Created by JoachimWagner on 09.12.2026.
//

#pragma once
#include <memory>
#include <ostream>
#include <string>
#include <vector>
/**
 * Composite: Einzelobjekte (Leaf) und Gruppen (Node) haben dieselbe Schnittstelle.
 * Wer einen AbstractNode in der Hand hat, muss nicht wissen, ob dahinter ein
 * Blatt oder ein ganzer Teilbaum steckt.
 *
 * enable_shared_from_this: Ein Knoten kann sich selbst als shared_ptr/weak_ptr
 * ausgeben. Das braucht Node::append, um sich dem Kind als Elternteil zu melden.
 */
class AbstractNode  : public std::enable_shared_from_this<AbstractNode> {
public:
    using AbstractNodeShared = std::shared_ptr<AbstractNode>;
    using AbstractNodeWeak = std::weak_ptr<AbstractNode>;
    using Children = std::vector<AbstractNodeShared>;

    explicit AbstractNode(const std::string &name = "undef") : name_(name) {}

    // Knoten werden nur über shared_ptr weitergegeben, nie kopiert.
    AbstractNode(const AbstractNode &other) = delete;
    AbstractNode(AbstractNode &&other) = delete;
    auto operator=(const AbstractNode &other) -> AbstractNode & = delete;
    auto operator=(AbstractNode &&other) -> AbstractNode & = delete;
    virtual ~AbstractNode() = default;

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

    friend auto operator<<(std::ostream &os, const AbstractNode &node) -> std::ostream & {
        node.print(os);
        return os;
    }

    // Ein Blatt hat keine Kinder und liefert deshalb eine leere Liste. So kann
    // man bei jedem Knoten ohne Typprüfung nach den Kindern fragen.
    virtual auto getChildren() const -> const Children & {
        static Children dummy{};
        return dummy;
    }

private:
    std::string name_;
    AbstractNodeWeak parent_;
};
