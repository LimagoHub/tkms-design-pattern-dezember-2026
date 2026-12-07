#include <iostream>

#include "firma/Firma.h"
#include "mitarbeiter/GehaltsEmpfaenger.h"
#include "mitarbeiter/LohnEmpfaenger.h"
#include "mitarbeiter/visitor/PrintVisitor.h"

int main() {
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

    return 0;
}
