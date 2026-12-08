#include <iostream>
#include "Singleton.h"

auto anderesModul() -> void {
    // Kein Übergeben nötig: Der Zugriff geht über die statische Methode.
    Singleton::instance().log("Meldung aus anderesModul()");
}

auto main() -> int {
    std::cout << "main startet (noch kein Singleton erzeugt)\n";

    Singleton &a = Singleton::instance();   // erster Aufruf -> Konstruktor läuft jetzt
    a.log("Meldung aus main()");
    anderesModul();

    Singleton &b = Singleton::instance();
    std::cout << "Gleiche Instanz? " << std::boolalpha << (&a == &b) << "\n";  // true
    std::cout << "Anzahl Meldungen: " << b.count() << "\n";                     // 2

    // Singleton copy = a;                   // Fehler: Kopierkonstruktor gelöscht
    // Singleton s;                          // Fehler: Konstruktor privat
    return 0;
}

// Wann Singleton NICHT verwenden?
//  - Es ist globaler Zustand: Funktionen hängen versteckt davon ab, und Tests
//    können sich gegenseitig beeinflussen.
//  - Bessere Alternative meist: das Objekt einmal erzeugen und per Konstruktor
//    übergeben (Dependency Injection).
//  - Zerstörungsreihenfolge statischer Objekte ist bei mehreren Singletons
//    schwer zu kontrollieren.