#include <algorithm>
#include <iostream>
#include <memory>

#include "composite/Konto.h"
#include "composite/KontoGruppe.h"
#include "composite/visitor/PrintVisitor.h"
#include "composite/visitor/KontoGruppenSaldenVisitor.h"
#include "composite/visitor/WeltspartagVisitor.h"
#include "composite/visitor/ZinsenVisitor.h"

using namespace composite;
auto travers(const std::shared_ptr<AbstractBankNode> &node) -> void {
        std::cout << *node << std::endl;
        for (auto &child : node->getChildren()) {
                travers(child);
        }
}

auto main() -> int {
        auto root = std::make_shared<KontoGruppe>("Root");

        auto e1 = std::make_shared<KontoGruppe>("E1");
        auto e2 = std::make_shared<KontoGruppe>("E2");
        auto e3 = std::make_shared<KontoGruppe>("E3");

        root->append(e1);
        root->append(e2);
        root->append(e3);

        auto e3_1 = std::make_shared<KontoGruppe>("E3_1");
        auto e3_2 = std::make_shared<KontoGruppe>("E3_2");
        auto e3_3 = std::make_shared<KontoGruppe>("E3_3");

        e3->append(e3_1);
        e3->append(e3_2);
        e3->append(e3_3);

        auto e2_1 = std::make_shared<Konto>("E2_1");
        auto e2_2 = std::make_shared<Konto>("E2_2");

        e2_1->setSaldo(100);
        e2_2->setSaldo(50);

        e2->append(e2_1);
        e2->append(e2_2);

        //travers(root);
        root->ausgabe();

        // Range-for: läuft mit dem Iterator über den ganzen Baum
        std::cout << "--- for-Schleife ---\n";
        for (auto &knoten : *root) {
                std::cout << knoten.getName() << " ";
        }
        std::cout << "\n";

        // std::for_each aus <algorithm>: dieselbe Schleife als Algorithmus
        std::cout << "--- std::for_each ---\n";
        std::for_each(root->begin(), root->end(), [](const AbstractBankNode &knoten) {
                std::cout << knoten.getName() << " ";
        });
        std::cout << "\n";

        // Iterator + Visitor: Ausgabe
        std::cout << "--- PrintVisitor ---\n";
        visitor::PrintVisitor printVisitor;
        root->iterate(printVisitor);

        // Summe aller Salden: einmal ab Root, einmal nur der Teilbaum E2
        std::cout << "--- KontoGruppenSaldenVisitor (Root, dann nur E2) ---\n";
        visitor::KontoGruppenSaldenVisitor saldenVisitor;
        root->iterate(saldenVisitor);
        e2->iterate(saldenVisitor);

        // Visitors, die etwas verändern: Weltspartag (5 Euro je Konto), dann 2,5 % Zinsen
        std::cout << "--- Weltspartag ---\n";
        visitor::WeltspartagVisitor weltspartagVisitor;
        root->iterate(weltspartagVisitor);
        root->iterate(printVisitor);
        root->iterate(saldenVisitor);

        std::cout << "--- Zinsen 2.5 Prozent ---\n";
        visitor::ZinsenVisitor zinsenVisitor{2.5};
        root->iterate(zinsenVisitor);
        root->iterate(printVisitor);
        root->iterate(saldenVisitor);

        return 0;
}
