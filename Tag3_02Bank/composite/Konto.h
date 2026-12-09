//
// Created by JoachimWagner on 09.12.2026.
//

#pragma once

#include "AbstractBankNode.h"

namespace composite {

    // Das Blatt: ein einzelnes Konto mit Saldo. Hat keine Kinder.
    class Konto : public AbstractBankNode {
    public:
        using AbstractBankNode::AbstractBankNode;

        auto print(std::ostream &os) const -> void override {
            os << std::string{"Konto: "};
            AbstractBankNode::print(os);
            os << " Saldo: " << getSaldo();
        }

        auto getSaldo() const -> double { return saldo; }
        auto setSaldo(double newSaldo) -> void { saldo = newSaldo; }

        auto accept(Visitor &visitor) -> void override {
            visitor.visit(*this);
        }

    private:
        double saldo{0};
    };

} // namespace composite
