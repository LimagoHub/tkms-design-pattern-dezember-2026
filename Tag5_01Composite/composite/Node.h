//
// Created by JoachimWagner on 09.12.2026.
//

#pragma once

#include "AbstractNode.h"

// Der innere Knoten: hält Kinder, die Blätter oder wieder Knoten sein können.
class Node : public AbstractNode {
public:
    using AbstractNode::AbstractNode;

    auto print(std::ostream &os) const -> void override {
        os << std::string{"Node: "};
        AbstractNode::print(os);
    }

    auto getChildren() const -> const Children & override {
        return children;
    }

    auto append(const AbstractNodeShared &child) -> void {
        child->setParent(weak_from_this());
        children.push_back(child);
    }

private:
    Children children;
};
