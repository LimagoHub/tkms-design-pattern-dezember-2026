#include <iostream>

#include "firma/Firma.h"
#include "mitarbeiter/GehaltsEmpfaenger.h"
#include "mitarbeiter/LohnEmpfaenger.h"
#include "mitarbeiter/visitor/PrintVisitor.h"
#include "mitarbeiter/visitor/ResetArbeitszeitVisitor.h"
#include "mitarbeiter/visitor/StatistikVisitor.h"

auto main() -> int {
    // Die Mitarbeiter werden vor der Firma angelegt und leben damit länger.
    mitarbeiter::GehaltsEmpfaenger g1("Schmidt", 2000);
    mitarbeiter::GehaltsEmpfaenger g2("Mueller", 1500);
    mitarbeiter::LohnEmpfaenger lohn1("Hinz", 20, 20);
    mitarbeiter::LohnEmpfaenger lohn2("Kunz", 15, 20);
    mitarbeiter::GehaltsEmpfaenger g3("Mayer", 1500);

    firma::Firma firma;
    firma.addMitarbeiter(g1);
    firma.addMitarbeiter(g2);
    firma.addMitarbeiter(lohn1);
    firma.addMitarbeiter(lohn2);
    firma.addMitarbeiter(g3);

    //firma.ausgabe();

    mitarbeiter::visitor::PrintVisitor printVisitor;
    firma.iterate(printVisitor);

    std::cout << "\n--- nach ResetArbeitszeitVisitor ---\n";
    mitarbeiter::visitor::ResetArbeitszeitVisitor resetVisitor;
    firma.iterate(resetVisitor);
    firma.iterate(printVisitor);

    // Dritter Visitor: zählt alles in einem Durchlauf.
    std::cout << "\n--- StatistikVisitor ---\n";
    mitarbeiter::visitor::StatistikVisitor statistik;
    firma.iterate(statistik);   // init() setzt zurück, dispose() gibt aus

    return 0;
}
