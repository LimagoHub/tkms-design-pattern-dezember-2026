# tkms-design-pattern-dezember-2026

## Seminarverlauf

| Tag | Ordner | Pattern | Kategorie | Beispiel |
|-----|--------|---------|-----------|----------|
| 1 | `tag1_01decorator` | Decorator | Strukturmuster | Taschenrechner mit Logging und Zugriffsschutz |
| 1 | `Tag1_01Factory` | Factory (Simple Factory mit Optionen) | Erzeugungsmuster | Fabrik baut die Decorator-Kette |
| 1 | `tag1_02singleton` | Singleton | Erzeugungsmuster | Meyers-Singleton |
| 1 | `tag1_03Flyweight` | Flyweight | Strukturmuster | Zeichen mit Attribut „fett" |
| 1 | `Tag1_03FlyweightWeakPtr` | Flyweight (Erweiterung) | Strukturmuster | Pool mit `weak_ptr`, räumt sich selbst auf |
| 1 | `tag1_04Visitor` | Visitor (Zwischenstand) | Verhaltensmuster | Mitarbeiter einer Firma |
| 1 | `Tag1_05State` | State | Verhaltensmuster | Business mit Zustand A/B |
| 1 | `Tag1_06TrafficLight` | State | Verhaltensmuster | Ampel mit Aus/Rot/Grün |
| 2 | `Tag2_01Observer` | Observer | Verhaltensmuster | Schwein, das zu fett wird |
| 2 | `Tag2_02Command` | Command (+ Memento, Singleton, Factory) | Verhaltensmuster | Rechner mit Undo/Redo |
| 2 | `Tag2_03Bank` | Composite + Iterator + Visitor | Struktur-/Verhaltensmuster | Konten und Kontogruppen |
| 2 | `Tag2_03Memento` | Memento | Verhaltensmuster | Schwein speichern und wiederherstellen |
| 2 | `Tag2_04Iterator` | Iterator | Verhaltensmuster | Eigener Container mit STL-Iterator |
| 2 | `Tag2_05Builder` | Builder | Erzeugungsmuster | `Person` mit Fluent-API |
| 3 | `Tag3_01Template` | Template Method | Verhaltensmuster | Zeichen und Zeilen in einer Datei zählen |
| 3 | `Tag3_02Composite` | Composite | Strukturmuster | Baum aus Knoten und Blättern |
| – | `ObserverMitAny` | Observer (Variante) | Verhaltensmuster | Event mit `std::function` und `std::any` |
| – | `LoggerProjekt` | Dependency Injection / Strategy | – | Logger mit austauschbarem `Writer` (nur Gerüst) |

## Entwicklung

Die Beispiele wachsen in Schritten. Jeder Abschnitt beschreibt, was im jeweiligen Ordner dazugekommen ist.

### Decorator (`tag1_01decorator`, Commit `9d2c278`)

1. **Ausgangslage:** `CalculatorImpl` rechnet und enthält zusätzlich Logging und Zugriffsprüfung. Der `Client` erzeugt den Rechner selbst, es gibt kein Interface und keine Injektion.
   Nachteil: Rechnen, Protokollieren und Zugriffsschutz sind in einer Klasse vermischt, und der Client ist fest an diese Klasse gekoppelt.
2. **Interface:** `math::Calculator` mit `add` und `sub` wird eingeführt, noch vor dem eigentlichen Umbau. Der Client arbeitet nur noch mit dem Interface.
3. **Umbau zum Decorator:** Logging und Zugriffsschutz wandern aus `CalculatorImpl` in eigene Klassen `CalculatorLogger` und `CalculatorSecure`.
   Beide implementieren `Calculator`, halten einen weiteren `Calculator` (`std::unique_ptr`) und reichen die Aufrufe weiter. Der `Client` bekommt seinen Rechner per Konstruktor übergeben.
4. **Zusammenbau in `main`:** `CalculatorImpl` → `CalculatorLogger` → `CalculatorSecure`. Die Reihenfolge der Ausgaben zeigt, dass der äußerste Decorator zuerst drankommt.

Hinweis: `CalculatorImpl::sub` ruft `add(a, -b)` absichtlich direkt auf. Dieser interne Aufruf läuft an den Decorators vorbei.

### Factory (`Tag1_01Factory`, Commit `5c17a0b`)

Aufbauend auf dem Decorator-Stand:

- `CalculatorFactory::create(Options)` baut die Kette aus `CalculatorImpl`, `CalculatorLogger` und `CalculatorSecure` an einer Stelle zusammen. `Options` enthält die Schalter `logging` und `secure`.
- Reihenfolge der Kette: Impl → Logger → Secure, also Secure außen.
- `create()` ohne Argument liefert den nackten Rechner.
- `main` zeigt drei Konfigurationen mit derselben Fabrik: Standard, nur Logging, Logging und Secure.
- Der `Client` kennt nur das Interface und weiß nicht, wie viele Decorators dahinterstecken.

### Singleton (`tag1_02singleton`, Commit `5b3fa13`)

1. **Konstruktor privat:** Niemand außerhalb der Klasse kann `Singleton`-Objekte anlegen. Der Destruktor ist ebenfalls privat.
2. **Kopieren und Verschieben gelöscht** (`= delete`): Die Instanz lässt sich nicht duplizieren.
3. **Zugriff über `instance()`:** Die statische Methode enthält eine lokale `static`-Variable (Meyers-Singleton). Sie entsteht beim ersten Aufruf (lazy) und ist seit C++11 thread-sicher. Zurückgegeben wird eine Referenz, also kein `nullptr` und kein `delete` möglich.
4. **Zustand zeigt die gemeinsame Instanz:** `log()` zählt mit. `main` ruft `instance()` einmal direkt und einmal aus `anderesModul()` auf. Die Adressen sind gleich, der Zähler steht danach bei 2.
5. **Einordnung:** Am Ende von `main.cpp` steht, warum das Pattern mit Vorsicht zu nutzen ist (globaler Zustand, Tests, Zerstörungsreihenfolge).

### Flyweight (`tag1_03Flyweight` und `Tag1_03FlyweightWeakPtr`, Commit `58d546a`)

Grundvariante (`tag1_03Flyweight`):

1. **Unveränderliches Objekt:** `AttributedCharacter` hat `const`-Felder (`c_`, `bold_`) und einen privaten Konstruktor. Nur `getInstance(c, bold)` liefert Objekte. Unveränderlich heißt: gefahrlos teilbar.
2. **Pool:** Eine `std::map` vom Schlüssel `(Zeichen, fett)` auf ein `std::shared_ptr<const AttributedCharacter>`. Ist die Kombination vorhanden, wird das vorhandene Objekt zurückgegeben, sonst ein neues angelegt.
3. **Thread-Sicherheit:** Ein `std::mutex` schützt den Pool.
4. **Beispiel in `main`:** Gleiche Kombination ergibt dasselbe Objekt. Ein Text mit 28 Zeichen wird tausendmal aneinandergehängt, im Pool liegen trotzdem nur wenige Objekte. Die Position im Text ist der Index im Vektor und steckt nicht im Flyweight.
5. **Grenze:** Der Pool hält die Objekte bis zum Programmende, auch wenn sie niemand mehr braucht.

Erweiterung (`Tag1_03FlyweightWeakPtr`): Der Pool hält nur `std::weak_ptr`. Sobald niemand mehr ein Objekt benutzt, wird es zerstört, und beim nächsten Zugriff entsteht es neu. Die Methode heißt dort `get_instance`.

### Visitor (`tag1_04Visitor`, Commit `9e6ee51`, Zwischenstand)

Der Visitor ist noch in der einfachen Form. Bisherige Schritte:

1. **Klassenhierarchie:** `AbstractMitarbeiter` (Name, `toString`, `operator<<`) mit den Unterklassen `GehaltsEmpfaenger` (Gehalt) und `LohnEmpfaenger` (Stundenlohn, Arbeitszeit).
2. **Firma:** Sie verwaltet die Mitarbeiter als `std::reference_wrapper` im Vektor, besitzt sie also nicht. `addMitarbeiter` fügt hinzu, `removeMitarbeiter` entfernt per Adressvergleich (erase-remove). `ausgabe()` gibt alle über `operator<<` aus.
3. **Das Problem:** Jede neue Operation auf allen Mitarbeitern (ausgeben, Kosten berechnen, …) würde bedeuten, alle Mitarbeiterklassen anzufassen.
4. **Visitor-Interface:** `MitarbeiterVisitor` hat pro Mitarbeitertyp eine Methode `visit`. Vorwärtsdeklarationen genügen, ein zirkulärer `#include` entsteht nicht.
5. **Double Dispatch:** `AbstractMitarbeiter` bekommt `accept(visitor)` (rein virtuell), jede konkrete Klasse ruft darin `visitor.visit(*this)` auf. Erst dort ist der konkrete Typ bekannt und der Compiler wählt die passende Überladung. Der direkte Aufruf `visitor.visit(mitarbeiter.get())` in der Firma geht nicht, weil die Firma nur `AbstractMitarbeiter` kennt. Das Beispiel steht noch als Kommentar in `Firma::iterate`.
6. **Erster Visitor:** `PrintVisitor` gibt Mitarbeiter aus. `Firma::iterate(visitor)` ruft für jeden Mitarbeiter `accept` auf. `main` legt fünf Mitarbeiter an und ruft `firma.iterate(printVisitor)` auf.

Angelegt, aber noch nicht benutzt: `AbstractMitarbeiterVisitor` (Basisklasse, deren `visit`-Methoden nichts tun) und `removeMitarbeiter`. Die Fortsetzung folgt nach der Pause.
