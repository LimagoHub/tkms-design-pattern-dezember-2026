//
// Created by JoachimWagner on 09.12.2026.
//

#pragma once

#include "AbstractNode.h"

class Leaf : public AbstractNode {
public:
    using AbstractNode::AbstractNode;

    auto print(std::ostream &os) const -> void override {
        os << std::string{"Leaf: "};
        AbstractNode::print(os);
    }
};
