//
// Created by JoachimWagner on 09.12.2026.
//

#pragma once

#include "AbstractBankNode.h"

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

private:
    double saldo{0};
};
