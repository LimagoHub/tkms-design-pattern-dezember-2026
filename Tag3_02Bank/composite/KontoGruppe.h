//
// Created by JoachimWagner on 09.12.2026.
//

#pragma once

#include "AbstractBankNode.h"

// Der innere Knoten: eine Gruppe, die Konten und weitere Gruppen enthalten kann.
class KontoGruppe : public AbstractBankNode {
public:
    using AbstractBankNode::AbstractBankNode;

    auto print(std::ostream &os) const -> void override {
        os << std::string{"KontoGruppe: "};
        AbstractBankNode::print(os);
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
