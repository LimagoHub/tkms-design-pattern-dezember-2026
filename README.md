# tkms-design-pattern-dezember-2026

## Seminarverlauf

| Tag | Ordner | Pattern | Kategorie | Beispiel |
|-----|--------|---------|-----------|----------|
| 1 | `tag1_01decorator` | Decorator | Strukturmuster | Taschenrechner mit Logging und Zugriffsschutz |
| 1 | `Tag1_01Factory` | Factory (Simple Factory mit Optionen) | Erzeugungsmuster | Fabrik baut die Decorator-Kette |
| 1 | `tag1_02singleton` | Singleton | Erzeugungsmuster | Meyers-Singleton |
| 1 | `tag1_03Flyweight` | Flyweight | Strukturmuster | Zeichen mit Attribut „fett" |
| 1 | `Tag1_03FlyweightWeakPtr` | Flyweight (Erweiterung) | Strukturmuster | Pool mit `weak_ptr`, räumt sich selbst auf |
| 1 | `tag1_04Visitor` | Visitor | Verhaltensmuster | Mitarbeiter einer Firma |
| 1 | `tag1_05State` | State | Verhaltensmuster | Business mit Zustand A/B |
| 1 | `tag1_06TrafficLight` | State (Übung) | Verhaltensmuster | Ampel mit Aus/Rot/Grün |
| 2 | `Tag2_01Observer` | Observer | Verhaltensmuster | Schwein, das zu fett wird |
| 2 | `Tag2_02Command` | Command (+ Memento, Singleton, Factory) | Verhaltensmuster | Rechner mit Undo/Redo |
| 2 | `Tag2_03Memento` | Memento | Verhaltensmuster | Schwein speichern und wiederherstellen |
| 2 | `Tag2_03Iterator` | Iterator | Verhaltensmuster | Eigener Container mit STL-Iterator |
| 2 | `Tag2_04Template` | Template Method | Verhaltensmuster | Zeichen und Zeilen in einer Datei zählen |
| 2 | `Tag2_05Builder` | Builder | Erzeugungsmuster | `Person` mit Fluent-API |
| 2 | `Tag2_05BuilderCalculator` | Builder (Alternative zur Factory) | Erzeugungsmuster | Rechner mit `withLogging()` und `withSecure()` |
| 3 | `Tag3_01Composite` | Composite | Strukturmuster | Baum aus Knoten und Blättern |
| 3 | `Tag3_02Bank` | Composite + Iterator + Visitor | Struktur-/Verhaltensmuster | Konten und Kontogruppen mit Baum-Iterator und Visitors |
| 3 | `Tag3_03Facade` | Facade | Strukturmuster | Datenbank-Untersystem hinter der Klasse `Table` |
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

### Visitor (`tag1_04Visitor`, Commits `9e6ee51` und `0d78591`)

1. **Klassenhierarchie:** `AbstractMitarbeiter` (Name, `toString`, `operator<<`) mit den Unterklassen `GehaltsEmpfaenger` (Gehalt) und `LohnEmpfaenger` (Stundenlohn, Arbeitszeit).
2. **Firma:** Sie verwaltet die Mitarbeiter als `std::reference_wrapper` im Vektor, besitzt sie also nicht. `addMitarbeiter` fügt hinzu, `removeMitarbeiter` entfernt per Adressvergleich (erase-remove). `ausgabe()` gibt alle über `operator<<` aus.
3. **Das Problem:** Jede neue Operation auf allen Mitarbeitern (ausgeben, Kosten berechnen, …) würde bedeuten, alle Mitarbeiterklassen anzufassen.
4. **Visitor-Interface:** `MitarbeiterVisitor` hat pro Mitarbeitertyp eine Methode `visit`. Vorwärtsdeklarationen genügen, ein zirkulärer `#include` entsteht nicht.
5. **Double Dispatch:** `AbstractMitarbeiter` bekommt `accept(visitor)` (rein virtuell), jede konkrete Klasse ruft darin `visitor.visit(*this)` auf. Erst dort ist der konkrete Typ bekannt und der Compiler wählt die passende Überladung. Der direkte Aufruf `visitor.visit(mitarbeiter.get())` in der Firma geht nicht, weil die Firma nur `AbstractMitarbeiter` kennt. Das Beispiel steht noch als Kommentar in `Firma::iterate`.
6. **Erster Visitor:** `PrintVisitor` gibt Mitarbeiter aus. `Firma::iterate(visitor)` ruft für jeden Mitarbeiter `accept` auf.
7. **Zweiter Visitor:** `ResetArbeitszeitVisitor` setzt die Arbeitszeit der Lohnempfänger auf 0. Für Gehaltsempfänger tut er nichts. Dazu dient die Basisklasse `AbstractMitarbeiterVisitor`, deren `visit`-Methoden leer sind. Ein konkreter Visitor überschreibt nur, was ihn interessiert. Mit `using AbstractMitarbeiterVisitor::visit;` bleiben die nicht überschriebenen Überladungen sichtbar.
8. **`init` und `dispose`:** Das Interface bekommt zwei weitere Methoden. `Firma::iterate` ruft `init()` einmal vor dem ersten und `dispose()` einmal nach dem letzten Mitarbeiter auf. In der Basisklasse sind sie leer. `PrintVisitor` erbt jetzt ebenfalls von `AbstractMitarbeiterVisitor`.
9. **Dritter Visitor:** `StatistikVisitor` zählt Lohnempfänger und Gehaltsempfänger in einem Durchlauf. `init()` setzt die Zähler zurück, `dispose()` gibt die Statistik aus. Die Gesamtzahl wird nicht mitgezählt, sondern als Summe der beiden Gruppen berechnet. Zugriff über drei Getter und `operator<<`.

Was der Visitor kostet: Kommt ein neuer Mitarbeitertyp hinzu, muss das Interface und damit jeder Visitor erweitert werden. Dafür lassen sich neue Operationen ergänzen, ohne die Mitarbeiterklassen zu ändern.

### State (`tag1_05State`, Commit `0d78591`)

1. **Das Problem:** Das Verhalten von `Business` hängt vom Zustand (A oder B) ab. Ohne das Pattern stünde in jeder Methode ein `if` oder `switch` über den Zustand.
2. **State-Interface:** `State` enthält alle zustandsabhängigen Operationen: `drucken()`, `changeToA()` und `changeToB()`.
3. **Basisklasse mit Standardverhalten:** `AbstractState` wirft bei jeder Operation `std::logic_error` („in diesem Zustand nicht erlaubt“). Die konkreten Zustände überschreiben nur, was in ihnen erlaubt ist. Die Basisklasse hält einen Rückzeiger auf den Kontext, damit ein Zustand den Wechsel selbst auslösen kann. Das ist ein roher Zeiger ohne Besitz, denn der Kontext besitzt die Zustände.
4. **Konkrete Zustände:** `StateA` darf drucken und nach B wechseln, `StateB` darf drucken und nach A wechseln. Der Wechsel setzt `current` im Kontext.
5. **Kontext:** `Business` hält beide Zustände als `const std::shared_ptr<State>` und den aktuellen als `current`. Seine Methoden delegieren nur an `current`. Die beiden Zustandsklassen sind `friend`, damit sie `current` setzen können, ohne dass `Business` öffentliche Setter braucht.
6. **Zirkuläre Abhängigkeit:** Die Zustände kennen `Business`, `Business` kennt sie nur dem Namen nach (Vorwärtsdeklaration). Deshalb steht der Konstruktor von `Business` in `Business.cpp`, dort sind die Zustände vollständig bekannt.
7. **`main`:** Zuerst druckt A, nach `changeToB()` druckt B. Ein zweites `changeToB()` ist in B nicht erlaubt und wirft. Der Fehler wird mit `try`/`catch` abgefangen und ausgegeben.

### Ampel (`tag1_06TrafficLight`, Commits `2e2b084`, `e91d322` und `0b9a941`)

Übung zum State-Pattern. Die Ampel wächst in zwei Stufen.

**Stufe 1: Rot und Grün** (Musterlösung, Commit `e91d322`)

1. **Start (Commit `2e2b084`):** Das Interface `TrafficLightState` ist vorgegeben, mit `getColor()` und `nextColor()`. Der Rest ist die Aufgabe.
2. **Basisklasse:** `AbstractTrafficLightState` hält den Rückzeiger auf den Kontext und wirft bei jeder Operation `std::logic_error`. Rot und Grün brauchen das noch nicht, es wird erst wichtig, wenn Zustände dazukommen, die nicht alles können.
3. **Zustände:** `RedState` und `GreenState` erben direkt von der Basisklasse. `getColor()` liefert „RED“ bzw. „GREEN“, `nextColor()` wechselt zum anderen Zustand.
4. **Kontext:** `TrafficLight` hält beide Zustände als `const std::shared_ptr` und den aktuellen als `current`, startet bei Rot und delegiert nur. Die Zustände sind `friend`, damit sie `current` setzen können. Wie schon bei `Business` steht der Konstruktor in der `.cpp`, weil die Zustände dort vollständig bekannt sind.
5. **`main`:** Fünfmal weiterschalten und die Farbe ausgeben: RED, GREEN, RED, GREEN, RED.

**Stufe 2: Aus-Zustand und gemeinsame Basis** (Musterlösung, Commit `0b9a941`)

1. **Interface erweitert:** `TrafficLightState` bekommt `switchOn()` und `switchOff()`. Die Basisklasse `AbstractTrafficLightState` wirft dafür ebenfalls „nicht erlaubt“.
2. **Neuer Zustand `OffState`:** Erlaubt ist nur `switchOn()`, es wechselt nach Rot. Alles andere wirft. Hier zahlt sich die Basisklasse aus: `OffState` überschreibt eine einzige Methode, `getColor()` und `nextColor()` sind automatisch gesperrt.
3. **Gemeinsame Basis `AbstractTrafficLightColorState`:** Rot und Grün können beide ausgeschaltet werden. `switchOff()` (Wechsel nach Aus) steht deshalb einmal in dieser Zwischenklasse statt doppelt in `RedState` und `GreenState`. Beide erben jetzt von ihr.
4. **Kontext:** `TrafficLight` bekommt den Zustand `off`, der jetzt der Startzustand ist, sowie die Methoden `switchOn()` und `switchOff()`. Im Kommentar steht das Zustandsdiagramm: Aus → Rot ↔ Grün → Aus.
5. **`friend` wird nicht vererbt:** Auch `OffState` und `AbstractTrafficLightColorState` müssen im Kontext einzeln als `friend` genannt werden. Für die Zwischenklasse ist das nötig, weil dort `switchOff()` den Zustand wechselt. `RedState` und `GreenState` benötigen ihre Einträge für `nextColor()`.
6. **`main`:** Im ausgeschalteten Zustand wirft `nextColor()` (wird abgefangen und ausgegeben), dann `switchOn()`, fünfmal Farbe ausgeben und weiterschalten, am Ende `switchOff()`.

Damit ist die Übung vollständig: vier Zustandsklassen, zwei Basisklassen und ein Kontext.

### Observer (`Tag2_01Observer`, Commits `e86a708` und `b4ff14e`)

1. **Das Problem:** Ein `Schwein` soll andere Objekte benachrichtigen, wenn es zu schwer wird. Es soll dabei nicht wissen, wer zuhört (`Metzger`, `Spediteur`).
2. **Subjekt:** `Schwein` führt eine Liste von Beobachtern: `std::vector<std::function<void(Schwein *)>>`. `addPigTooFatListener()` meldet einen an, `firePigTooFatEvent()` ruft alle der Reihe nach auf. Ein eigenes Observer-Interface ist nicht nötig, `std::function` nimmt alles auf, was sich mit `Schwein *` aufrufen lässt.
3. **Auslöser:** `fuettern()` erhöht das Gewicht über `set_gewicht()`. Überschreitet es `MAX_WEIGHT` (20), wird zuerst der Zustand geändert und dann benachrichtigt. Die Beobachter sehen dadurch schon den neuen Wert.
4. **Drei Arten, einen Beobachter anzumelden** (Commit `e86a708`):
   - Lambda, das eine Elementfunktion des `Metzger` aufruft,
   - `std::bind(&Metzger::schlachten, &metzger, std::placeholders::_1)`, die ältere Schreibweise mit gleicher Wirkung. `_1` steht für das `Schwein *`, das der Aufrufer später übergibt,
   - Lambda auf ein anderes Objekt: ein Klassen-Template `Spediteur<Schwein>`.
5. **Generisches Ereignis** (Commit `e86a708`, Umbenennung in `b4ff14e`): `PropertyChangedEvent` meldet jede Änderung einer Eigenschaft, nicht nur „zu schwer“. Beobachter melden sich mit `subscribe()` an, `fire()` benachrichtigt sie.
6. **Ereignisdaten:** `PropertyChangedEventArgs` ist ein Aggregat mit `sender`, `propertyName`, `oldValue` und `newValue`. Alle Felder sind `const`, denn ein Ereignis ist unveränderlich: Es wird einmal mit Klammern `{this, "gewicht", alt, neu}` erzeugt und danach nur gelesen. Sender und Werte stecken in `std::any`, weil das Ereignis für jede Eigenschaft gelten soll. Der Beobachter muss wissen, welchen Typ er mit `std::any_cast` zurückholt (`int` für „gewicht“, `std::string` für „name“, `Schwein *` für den Sender). Ein falscher Typ wirft `std::bad_any_cast`.
7. **Einbau ins Schwein** (Commit `b4ff14e`): `set_name()` und `set_gewicht()` merken sich den alten Wert, ändern das Feld und lösen dann `propertyChangedEvent.fire(...)` aus. Ist der neue Wert gleich dem alten, passiert nichts. Das Ereignis ist ein öffentliches Attribut, damit sich beliebige Beobachter mit `schwein.propertyChangedEvent.subscribe(...)` anmelden können.
8. **`main`:** Das Schwein startet bei 10, elfmal füttern. Jeder Schritt gibt „Miss piggy: gewicht 10 -> 11“ usw. aus. Beim Gewicht 21 kommen zusätzlich die drei „zu schwer“-Beobachter. Am Ende benennt `set_name("Babe")` das Schwein um und das Ereignis meldet „Babe: name Miss piggy -> Babe“.

### Command (`Tag2_02Command`, Commits `5d17669`, `aed59e8`, `618582d` und `717174c`)

Ein kleiner Rechner, der Befehle von der Konsole liest. Die erste Version (Commit `5d17669`) kann `Add <zahl>` und `Print`. Danach kamen Undo/Redo und die weiteren Rechenbefehle dazu (Schritte 9 bis 14). Die Schnittstelle war von Anfang an dafür vorbereitet.

1. **Das Problem:** Eingabezeile, Rechner und Aktion sollen getrennt sein. `main` soll nicht für jeden Befehl ein `if` über den Text enthalten und den Rechner nicht kennen.
2. **Empfänger:** `math::Calculator` ist der Rechner mit `add`, `sub`, `mult`, `div`, `print` und `clear`. Er ist ein Meyers-Singleton, hier als `shared_ptr` mit `getInstance()`. Der Konstruktor ist privat, deshalb `new` statt `make_shared`.
3. **Command-Interface:** `command::Command` hat vier Operationen: `parse()` liest die Parameter aus den Wörtern der Eingabe, `execute()` führt aus, `undo()` macht rückgängig, `isQuery()` sagt, ob der Befehl nur etwas abfragt.
4. **Konkreter Befehl `AddCommand`:** `parse()` prüft, dass eine Zahl da ist, und wandelt sie mit `std::stod` um. Eine fehlende oder ungültige Zahl wirft `std::invalid_argument` mit einer lesbaren Meldung. `execute()` ruft `add(value)`, `undo()` ist das Gegenstück `sub(value)`. Der Befehl merkt sich den Wert, damit er sich selbst umkehren kann. Das ist der Kern des Patterns.
5. **Abfragen: `AbstractQuery`:** Befehle wie `Print` ändern nichts am Rechner. Die Zwischenklasse setzt dafür `parse()` auf „nichts tun“, `isQuery()` auf `true` und lässt `undo()` mit `std::logic_error` scheitern. Beides ist `final`, damit eine Abfrage nicht versehentlich rückgängig gemacht werden kann. `PrintCommand` muss nur noch `execute()` schreiben. Die Unterscheidung wird später für die Historie gebraucht: Abfragen kommen nicht hinein.
6. **Vorwärtsdeklaration:** `AbstractQuery` deklariert `math::Calculator` nur und führt den Alias `Calc` ein. Vollständig bekannt muss der Rechner erst in `PrintCommand` sein.
7. **`CommandFactory`:** `create(line)` zerlegt die Zeile mit `std::regex` an Leerzeichen in Wörter, wählt anhand des ersten Wortes die Befehlsklasse, ruft `parse()` und gibt den Befehl als `shared_ptr<Command>` zurück. Ein unbekanntes Wort ergibt `nullptr`. So kennt `main` keine konkrete Befehlsklasse.
8. **`main`:** Eine Schleife liest Zeilen mit `std::getline` (Prompt `#>`), endet bei „ende“ oder Ende der Eingabe, lässt die Factory den Befehl bauen und ruft `execute()`. „Unbekannter Befehl“ wird gemeldet, Ausnahmen werden abgefangen und als „Fehler: …“ ausgegeben, die Schleife läuft weiter.

**Erweiterung: Undo/Redo, weitere Befehle, Memento** (Commits `aed59e8`, `618582d` und `717174c`)

9. **`AbstractCommand`** (Commit `aed59e8`): Alle Befehle, die den Rechner ändern, erben von dieser Basisklasse. `execute()` ist `final` und legt den Ablauf fest: erst den Zustand sichern, dann `doAction()` aufrufen. Das ist ein Template Method. `undo()` stellt den gesicherten Zustand wieder her, `isQuery()` ist `false`, `parse()` tut standardmäßig nichts. Die Unterklassen liefern nur `doAction()` und bei Bedarf `parse()`. Wie man ihre Wirkung umkehrt, müssen sie nicht wissen. Bei `Add` war das zuvor `sub`, das klappt aber nur, wenn sich die Wirkung exakt umkehren lässt. Für `Clear` ginge es nicht, der alte Wert wäre weg.
10. **Erste Fassung der Sicherung:** `execute()` merkt sich `oldValue`, den Speicherwert des Rechners vor der Änderung, und `undo()` schreibt ihn mit `setMemory()` zurück. Das funktioniert, aber der Rechner braucht dafür einen öffentlichen Setter für seinen Speicher. Das bricht die Kapselung: Jeder könnte den Wert von außen überschreiben.
11. **Die Historie `CommandHistory`** (Übung, Commits `aed59e8` und `618582d`): zwei Stapel. `add()` legt einen Befehl auf den `undoStack` und leert den `redoStack`, denn nach einer neuen Aktion ist Redo hinfällig. Abfragen (`isQuery()`) kommen nicht hinein. `undo()` nimmt den obersten Befehl, ruft dessen `undo()` und legt ihn auf den `redoStack`. `redo()` macht es umgekehrt und führt den Befehl dabei erneut aus. Ist der Stapel leer, kommt „Can't undo“ bzw. „Can't redo“. `main` erkennt die Eingaben `undo` und `redo` selbst und legt jeden ausgeführten Befehl in die Historie.
12. **Weitere Befehle:** `SubCommand`, `MultCommand` und `DivCommand` (Commit `618582d`) erben alle von `AbstractCommand`. Jeder hat nur `parse()` (eine Zahl lesen) und `doAction()`. Die Factory kennt `Sub`, `Mult` und `Div`. `Div 0` wirft im Rechner eine Ausnahme. Weil `execute()` dann nicht normal zurückkehrt, kommt der Befehl nicht in die Historie und der Rechner behält seinen Wert.
13. **Memento im Rechner** (Commit `717174c`): Statt der öffentlichen `setMemory()` gibt der Rechner jetzt sein Memento heraus. `CalculatorMemento` ist ein Interface ohne Methoden: Wer es besitzt, kann es nur aufbewahren und zurückgeben. Das echte Memento `MyCalculatorMemento` ist eine private, im `Calculator` verschachtelte Klasse mit einem `const`-Feld für den Speicherwert. `getMemento()` erzeugt es, `setMemento()` holt es mit `dynamic_pointer_cast` zurück und stellt den Wert wieder her. Ein fremdes Memento ergibt `nullptr` und damit `std::invalid_argument`. `setMemory()` ist jetzt privat, `getMemory()` bleibt für Lesezugriffe.
14. **`AbstractCommand` angepasst** (Commit `717174c`): Statt `oldValue` hält die Basisklasse ein `std::shared_ptr<CalculatorMemento>`. `execute()` ruft `getMemento()`, `undo()` ruft `setMemento()`. Die Befehle und die Historie sind davon nicht betroffen. Die Befehle (der „Caretaker“) halten das Memento, ohne hineinsehen zu können.

### Memento (`Tag2_03Memento`, Commit `618582d`)

Zustand eines Objekts sichern und später wiederherstellen, ohne seine Kapselung zu verletzen. Beispiel ist wieder das `Schwein`, diesmal ohne Beobachter.

1. **Das Problem:** Das Schwein hat private Felder `name` und `gewicht`. Soll man seinen Zustand speichern und zurückholen können, ohne dass dafür Getter und Setter für alles nötig sind oder fremder Code den Zustand lesen oder verfälschen kann?
2. **Drei Rollen:** Das `Schwein` (erbt von der kleinen Basisklasse `Tier` mit virtuellem Destruktor) ist der Originator, es erzeugt und liest Mementos. Das Memento ist der Schnappschuss. `main` ist der Caretaker, es bewahrt das Memento nur auf.
3. **Das Interface `SchweineMemento`:** Absichtlich ohne Methoden, mit virtuellem Destruktor. Der Caretaker sieht nur diesen Typ und kann nichts auslesen.
4. **Das echte Memento `MySchweineMemento`:** Eine private, im `Schwein` verschachtelte Klasse. Sie speichert Name und Gewicht in `const`-Feldern, ein Memento ist ein unveränderlicher Schnappschuss. Nur das Schwein kennt den Typ.
5. **Sichern und Wiederherstellen:** `getMemento()` gibt ein `std::shared_ptr<SchweineMemento>` mit dem aktuellen Zustand zurück. `setMemento()` wandelt es mit `std::dynamic_pointer_cast` in den echten Typ um. Ist das nicht möglich, weil das Memento nicht von einem Schwein stammt, wirft es `std::invalid_argument`. Sonst werden Name und Gewicht zurückgesetzt.
6. **`main`:** Das Schwein wird ausgegeben, `getMemento()` merkt den Zustand, `fuettern()` ändert das Gewicht, `setMemento()` stellt den alten Zustand wieder her.
7. **Verbindung zum Command:** Dasselbe Prinzip steckt jetzt im Rechner von `Tag2_02Command`. Dort sichert `AbstractCommand` vor jeder Änderung ein Memento und macht damit Undo möglich.

### Iterator (`Tag2_03Iterator`, Commit `d971133`)

Ein eigener Container, den man durchlaufen kann, ohne zu wissen, wie er die Elemente speichert. Das Beispiel besteht aus zwei Dateien: `Integers.h` (Container und Iterator) und `main.cpp` (vier Arten, den Container zu durchlaufen).

**Das Problem und die Idee**

1. **Das Problem:** Der Aufrufer soll die Elemente eines Containers der Reihe nach besuchen, ohne dessen Aufbau zu kennen. Heute ist es ein Array, morgen vielleicht eine verkettete Liste oder ein Baum. Gäbe der Container sein Array heraus, wäre jede Schleife im Programm an dieses Array gekoppelt. Eine Änderung der Speicherung bräuchte Änderungen an allen Stellen, die den Container benutzen.
2. **Die Idee:** Das Durchlaufen wird in ein eigenes Objekt ausgelagert, den Iterator. Er weiß, wo man gerade steht und wie man zum nächsten Element kommt. Der Container liefert den Iterator, der Aufrufer benutzt nur ihn.
3. **Die Rollen:** `Integers` ist das Aggregat (der Container). `Integers::Iterator<T>` ist der Iterator. `main` ist der Client, der nur `begin()`, `end()` und die Operationen des Iterators kennt.
4. **In C++ steckt das Pattern in der Sprache:** Im ursprünglichen Pattern ist der Iterator ein Interface mit Methoden wie `first()`, `next()`, `isDone()` und `currentItem()`. C++ geht einen anderen Weg: Der Iterator verhält sich wie ein Zeiger. Mit `*` greift man auf das Element zu, mit `++` geht man weiter, mit `==` und `!=` vergleicht man. Es gibt kein gemeinsames Basis-Interface und keine virtuellen Aufrufe, der Compiler löst alles zur Übersetzungszeit auf. Wer `begin()` und `end()` anbietet, kann den Container mit Range-for, mit klassischen Schleifen und mit allen STL-Algorithmen benutzen (`std::for_each`, `std::accumulate`, `std::find`, `std::sort` und andere).

**Der Container `Integers`**

5. **Aufbau:** `Integers` hält ein festes Array `int data[SIZE]{}` mit `SIZE` = 10. Die Klammern `{}` setzen alle Elemente auf 0. Das Array ist `private`, von außen kommt man nur über die Iteratoren heran. Genau das ist der Gewinn: Die Speicherung ist ein Geheimnis des Containers.
6. **Die Konstante `SIZE`:** Sie ist `static constexpr std::size_t` und öffentlich, damit man sie von außen lesen kann. Sie steht im Header, braucht aber keine Definition in einer `.cpp`, weil `constexpr static` seit C++17 automatisch `inline` ist.

**Der Iterator als Klassen-Template**

7. **Warum ein Template?** Es gibt zwei Fälle. Ein veränderbarer Container braucht einen Iterator, über den man Elemente lesen und schreiben darf. Ein `const`-Container darf nur gelesen werden. Beide Iteratoren sind bis auf den Elementtyp identisch. Statt den Code zu kopieren, steht er einmal als `template<typename T> struct Iterator`. `Iterator<int>` liest und ändert, `Iterator<const int>` liest nur. Der Compiler erzeugt beide Klassen aus derselben Vorlage.
8. **Sichtbarkeit:** Die Vorlage steht im `private`-Bereich von `Integers`. Von außen sieht man nur die zwei Aliase `Integers::iterator` und `Integers::const_iterator`. Der Aufrufer schreibt meist `auto`, so bleibt der Typ ein Implementierungsdetail. Die Namen `iterator` und `const_iterator` sind außerdem eine STL-Konvention, auf die sich Template-Code verlässt (zum Beispiel `typename C::iterator`).
9. **Zustand:** Der Iterator hält nur einen Zeiger `m_ptr` auf das aktuelle Element. Er kopiert keine Daten, ein Iterator ist billig und wird in der STL immer als Wert übergeben und kopiert.
10. **Konstruktor:** `explicit Iterator(pointer ptr)` nimmt den Zeiger. `explicit` verhindert, dass ein rohes `int *` stillschweigend zu einem Iterator wird. Der Konstruktor ist öffentlich, aber weil das ganze Template `private` in `Integers` liegt, kann ihn von außen niemand mit Namen aufrufen.

**Die Operationen**

11. **Dereferenzieren:** `operator*` liefert eine Referenz auf das Element (`reference` = `T &`). Weil sie eine Referenz ist, funktioniert `*iter += 1` und `i = 100` in der Range-for-Schleife. Bei `Iterator<const int>` ist `T` gleich `const int`, die Referenz also `const int &`, und Schreiben wird vom Compiler abgelehnt. Die Methode ist selbst `const`: Sie verändert den Iterator nicht, nur das Element dahinter.
12. **Pfeil:** `operator->` liefert den Zeiger auf das Element. Bei `int` ist das nicht nützlich, bei einem Container mit Objekten schon (`iter->methode()`). Ein vollständiger Iterator bietet ihn an, die Kategorie verlangt ihn.
13. **Weiterschalten, Prefix:** `operator++()` erhöht den Zeiger und gibt `*this` als Referenz zurück. Das ist die übliche und billigere Form.
14. **Weiterschalten, Postfix:** `operator++(int)` kopiert den Iterator, schaltet das Original weiter und gibt die Kopie zurück. Das `int` im Parameter hat keine Bedeutung. Es unterscheidet nur die Postfix- von der Prefix-Form. Weil die Kopie nötig ist, nimmt man in Schleifen `++iter` und nicht `iter++`.
15. **Vergleichen:** `==` und `!=` vergleichen die Zeiger. Sie stehen als `friend` direkt in der Klasse. Solche „Hidden Friends“ sind keine Elemente der Klasse, werden aber über den Typ der Argumente gefunden und stören keinen anderen Code. Mit zwei Parametern `const Iterator &` sind sie symmetrisch, und es lassen sich nur Iteratoren vom selben Typ vergleichen. `!=` muss man in C++17 selbst schreiben, erst C++20 leitet es aus `==` ab.

**Die fünf Aliase (`iterator_traits`)**

16. **Wozu?** Ein STL-Algorithmus bekommt nur zwei Iteratoren und muss wissen, wie er sie benutzen darf. Dafür liest er mit `std::iterator_traits<It>` fünf Aliase aus dem Iterator:
    - `iterator_category`: Was kann der Iterator? Hier `std::forward_iterator_tag`.
    - `difference_type`: Der Typ für Abstände zwischen Iteratoren, hier `std::ptrdiff_t`. Das Ergebnis von `std::distance` hat diesen Typ.
    - `value_type`: Der Typ der Elemente, hier `T`.
    - `pointer`: Der Zeigertyp, hier `T *`. Er ist der Rückgabetyp von `operator->`.
    - `reference`: Der Referenztyp, hier `T &`. Er ist der Rückgabetyp von `operator*`.
17. **Warum selbst definiert?** Früher erbte man dafür von `std::iterator<...>`. Diese Basisklasse ist seit C++17 veraltet. Heute schreibt man die fünf Aliase in den Iterator.
18. **Was die STL damit macht:** `std::distance` und `std::advance` wählen anhand der Kategorie den Algorithmus. Bei einem Random-Access-Iterator genügt eine Subtraktion, bei einem Forward-Iterator muss gezählt werden. Fehlen die Aliase, lassen sich viele Algorithmen und Hilfen wie `std::distance` mit dem Iterator nicht übersetzen.

**Die Kategorie**

19. **Die Hierarchie:** Die STL kennt fünf Kategorien, jede erweitert die vorherige. Input liest einmal vorwärts (Eingabestrom). Output schreibt einmal vorwärts. Forward kann mehrfach vorwärts durchlaufen. Bidirectional läuft zusätzlich rückwärts (`std::list`). Random Access erlaubt zusätzlich Sprünge wie `it + n` (`std::vector`, Array).
20. **Hier: Forward.** Der Iterator läuft nur vorwärts, aber man kann ihn kopieren und denselben Weg mehrfach gehen. Mehr als ein Zeiger steckt nicht dahinter, deshalb wäre bei diesem Array sogar Random Access möglich: Es fehlten `--`, `+`, `-`, `[]` und die Vergleiche `<`, `>`. Die Kategorie sollte man ehrlich angeben. Wer mehr verspricht, als der Iterator kann, bekommt Fehler in Algorithmen, die diese Fähigkeit nutzen.
21. **Standardkonstruktor:** Die STL verlangt von einem Forward-Iterator, dass er sich ohne Argument anlegen lässt (`Iterator it;`). Deshalb gibt es `Iterator() = default;`, und der Zeiger ist mit `m_ptr{nullptr}` vorbelegt. Ein so angelegter Iterator zeigt auf nichts und darf nur zugewiesen oder verglichen werden. Damit erfüllt der Iterator die Anforderungen auch bei strengeren Algorithmen und bei Concept-Prüfungen in C++20. Eine Zeile `static_assert(std::is_default_constructible_v<Integers::iterator>)` würde es prüfen.

**`begin()` und `end()`**

22. **Halboffener Bereich:** `begin()` zeigt auf das erste Element, `end()` hinter das letzte. Das ist die Konvention der STL, der Bereich ist `[begin, end)`. Das Ende ist der Platz hinter dem letzten Element. Man darf ihn vergleichen, aber nicht dereferenzieren. Ein leerer Container hat `begin() == end()`, und die Schleife läuft keinmal. Mit einem „Letztes Element“ als Ende ginge das nicht.
23. **Vier Funktionen statt zwei:** `begin()` und `end()` gibt es je einmal für den veränderbaren Container (liefert `iterator`) und einmal für den `const`-Container (liefert `const_iterator`). Beim Aufruf entscheidet der Compiler anhand der Konstantheit des Containers. Weil beides eigene Typen sind, braucht es kein `const_cast`: Der `const`-Container gibt nie einen schreibenden Iterator heraus.
24. **Trailing Return Type:** `auto begin() -> iterator` ist nur eine andere Schreibweise für `iterator begin()`. Der Rückgabetyp steht hinten, das ist der durchgehende Stil in diesem Projekt.

**Der Aufruf in `main`**

25. **Wie der Compiler Range-for übersetzt:** `for (auto &i : integers) { ... }` wird zu:
    ```cpp
    auto first = integers.begin();
    auto last  = integers.end();
    for (; first != last; ++first) {
        auto &i = *first;
        ...
    }
    ```
    Mehr braucht Range-for nicht. Deshalb funktioniert es mit jedem Typ, der `begin()` und `end()` anbietet, deren Iteratoren `!=`, `++` und `*` können.
26. **Vier Wege über denselben Container:**
    1. Range-for schreibend (`auto &`): Setzt jedes Element auf 100.
    2. Range-for lesend (`auto const &`): Gibt sie aus. Die Ausgabe ist `100 100 100 100 100 100 100 100 100 100`.
    3. Klassische Schleife mit `++iter`: Erhöht jedes Element um 1. Das ist die Form aus Punkt 25, nur von Hand geschrieben.
    4. `std::for_each` mit einem Lambda: Gibt jedes Element aus, jetzt `101 101 ...`. Der Algorithmus braucht nur zwei Iteratoren und wählt über die Aliase aus Punkt 16 sein Verhalten.
27. **Der `const`-Container:** `summe(const Integers &)` ruft `std::accumulate` auf. Weil der Parameter `const` ist, liefern `begin()` und `end()` hier `const_iterator`. Das Ergebnis ist 10 mal 101 gleich 1010. Wollte man in `summe` über `auto &` schreiben (`for (auto &i : integers) i = 0;`), meldet der Compiler einen Fehler: Das Element ist `const int &`. Genau das soll die `const`-Überladung leisten.

**Was das Pattern bringt und was es kostet**

28. **Entkopplung:** Würde man `Integers` auf eine verkettete Liste umstellen, bliebe `main` unverändert. Nur `Integers.h` bekäme einen anderen Iterator, dessen `operator++` einem Zeiger auf den nächsten Knoten folgt statt `++m_ptr` zu rechnen. Der Client, `summe` und alle Algorithmen laufen weiter.
29. **Mehrere Iteratoren gleichzeitig:** Jeder Iterator hat seinen eigenen Zustand. Zwei Schleifen (zum Beispiel verschachtelt) laufen unabhängig über denselben Container. Wäre der Fortschritt im Container selbst gespeichert, ginge das nicht.
30. **Externer Iterator:** Der Aufrufer steuert den Ablauf (`++iter`, wann er abbricht). Das Gegenstück wäre ein interner Iterator, bei dem der Container eine Funktion für jedes Element aufruft. `std::for_each` sieht für den Aufrufer so aus, ist aber nur ein Algorithmus über zwei externe Iteratoren.
31. **Grenzen:** Ein Iterator kann ungültig werden. Fügt man bei einem Container mit dynamischem Speicher (`std::vector`) Elemente hinzu oder löscht welche, kann ein Iterator ins Leere zeigen. Dieser Container hat eine feste Größe, dort kann das nicht passieren. Außerdem prüft er nichts: Ein Iterator hinter `end()` ist ein Fehler, den weder der Compiler noch die Laufzeit melden. Wer eine Prüfung braucht, baut sie in `operator*` ein oder nimmt die Debug-Modi der Standardbibliothek.
32. **Weitere Iteratoren:** Ein Container kann mehrere Durchlaufarten anbieten, etwa rückwärts (`rbegin()`, `rend()`) oder nur gerade Elemente. Jede Art ist ein weiterer Iterator-Typ. Bei Bäumen (`Tag3_02Bank`) gibt es mehrere Möglichkeiten, einen Baum zu durchlaufen. Dort muss sich der Iterator merken, wo er im Baum steht, und ist deutlich aufwendiger.

### Template Method (`Tag2_04Template`, Commit `52fe180`)

Ein Datei-Prozessor liest eine Textdatei Zeichen für Zeichen und reicht jedes Zeichen an beliebige Zähler weiter. Die Zähler legen den Ablauf gemeinsam fest, nur das Zählen selbst unterscheidet sie.

1. **Das Problem:** Zeichen zählen und Zeilen zählen laufen fast gleich ab: auf null setzen, jedes Zeichen prüfen, am Ende das Ergebnis ausgeben. Nur die Prüfung ist verschieden. Dieser gemeinsame Rahmen soll nur einmal geschrieben stehen.
2. **Das Interface `CharacterHandler`:** Es hat drei Operationen: `init()`, `process(char)` und `dispose()`. Der Ablauf ist: einmal `init()`, dann `process()` für jedes Zeichen, am Ende `dispose()`.
3. **Der Aufrufer `FileProcessor`:** `addHandler()` nimmt beliebig viele `CharacterHandler` entgegen, als `std::reference_wrapper` im Vektor, ohne Besitz. `run()` öffnet die Datei, ruft bei allen `init()`, gibt jedes gelesene Zeichen an alle weiter und ruft am Ende `dispose()`. Lässt sich die Datei nicht öffnen, gibt er eine Fehlermeldung aus. Der Prozessor kennt keinen konkreten Zähler.
4. **Die Template Method `AbstractCounter`:** `init()` und `dispose()` sind `final`. `init()` setzt den Zähler auf null. `dispose()` gibt den Namen des Zählers und seinen Stand aus. Bei jedem Zähler laufen sie gleich ab und lassen sich nicht überschreiben. `process()` bleibt für die Unterklassen offen. Die geschützte Methode `incrementCounter()` zählt eins hoch.
5. **Der Name des Zählers:** `typeid(*this)` liefert den Typ des tatsächlichen Objekts, nicht den der Basisklasse. Wie `type_info::name()` aussieht, hängt vom Compiler ab. MSVC liefert lesbaren Text, GCC und Clang liefern einen verschlüsselten Namen wie `N9processor11LineCounterE`. Deshalb entscheidet der Präprozessor mit `#if defined(__GNUC__)`: Dort macht `abi::__cxa_demangle` wieder Text daraus, sonst wird der Name unverändert benutzt.
6. **Die konkreten Zähler:** `CharacterCounter` ruft bei jedem Zeichen `incrementCounter()` auf. `LineCounter` ruft es nur bei einem Zeilenumbruch (`'\n'`) auf. Mehr steht in diesen Klassen nicht: `process()` ist der variable Teil.
7. **`main`:** Legt beide Zähler an, übergibt sie dem `FileProcessor` und lässt ihn `../data/blind.txt` lesen. Nach dem Lauf gibt jeder Zähler seinen Stand aus. Mit einer Datei werden also zwei Auswertungen in einem Durchgang gemacht.
8. **Abgrenzung:** Die Template Method steckt in `AbstractCounter` (feste Schritte, variabler Teil in den Unterklassen). Der `FileProcessor` ruft die `CharacterHandler` über das Interface auf, wie ein Beobachter. Beide Ideen zusammen machen den Prozessor erweiterbar, ohne ihn zu ändern: Ein neuer Zähler braucht nur eine neue Unterklasse.

### Builder (`Tag2_05Builder`, Commit `4bc310c`)

Ein Objekt Schritt für Schritt zusammensetzen, statt es mit einem langen Konstruktor zu erzeugen.

1. **Das Problem:** `Person` hat vier Textfelder: Anrede, Vorname, Nachname und Ort. Der Konstruktor `Person(anrede, vorname, nachname, ort)` ist leicht zu verwechseln, denn alle vier Parameter haben denselben Typ. Der Compiler merkt es nicht, wenn Vor- und Nachname vertauscht sind. Außerdem sind nicht immer alle Angaben da.
2. **Die Person:** Sie hat Getter, Setter (mit `std::string_view` als Parameter) und `operator<<`. Der lange Konstruktor bleibt bestehen.
3. **Der Builder als verschachtelte Klasse:** `Person::PersonBuilder` darf die Person anlegen. Sein Konstruktor ist `private`, und `Person` ist `friend`. Nur `Person` kann also einen Builder erzeugen, von außen führt der Weg über die statische Methode `Person::builder()`.
4. **Fluent API:** Jede `with...()`-Methode setzt ein Feld und gibt `*this` als Referenz zurück. Dadurch lassen sich die Aufrufe verketten, und der Aufruf liest sich wie ein Satz mit benannten Angaben: `Person::builder().withAnrede("Frau").withNachname("Musterfrau").withOrt("Musterstadt").build()`. Nicht genannte Felder bleiben leer.
5. **`build()` liefert eine Kopie:** Der Builder hält seine Person als `shared_ptr` und gibt mit `std::make_shared<Person>(*person)` ein neues Objekt heraus, keinen Zeiger auf sein eigenes. Würde er sein Objekt zurückgeben, veränderte jedes weitere `with...()` auch die schon gebaute Person. In `build()` ist außerdem der Platz für Prüfungen („Nachname ist Pflicht“).
6. **`main`:** Baut eine Person ohne Vornamen und gibt sie aus.

### Builder als Alternative zur Factory (`Tag2_05BuilderCalculator`, Commit `4bc310c`)

Dieselbe Aufgabe wie bei der Factory (`Tag1_01Factory`): Der Rechner soll wahlweise mit Logging und Zugriffsschutz ausgestattet werden. Diesmal mit einem Builder statt mit einem Options-Objekt.

1. **Ausgangslage:** `Calculator`, `CalculatorImpl`, `CalculatorLogger`, `CalculatorSecure` und `Client` kommen unverändert aus dem Decorator- und Factory-Beispiel. Der Client kennt nur das Interface `Calculator`.
2. **Der Builder:** `CalculatorBuilder` merkt sich in zwei Schaltern, ob `withLogging()` und `withSecure()` aufgerufen wurden. Beide Methoden geben wie beim `PersonBuilder` `*this` zurück. Der Aufruf liest sich so: `CalculatorBuilder().withLogging().withSecure().build()`.
3. **`build()` baut die Kette:** Es beginnt mit `CalculatorImpl`, packt bei Bedarf den `CalculatorLogger` darum und zuletzt `CalculatorSecure`. Die Reihenfolge ist fest, von innen nach außen. Deshalb spielt die Reihenfolge der `with`-Aufrufe keine Rolle. Secure steht außen, damit die Zugangsprüfung vor allem anderen läuft.
4. **`build()` ist `const`:** Der Builder bleibt unverändert und baut bei jedem Aufruf eine neue Kette. Man kann ihn weiterverwenden.
5. **`main`:** Vier Fälle: nackter Rechner, nur Logging, Logging und Secure (mit vertauschten `with`-Aufrufen) und ein wiederverwendeter Builder. Dort baut derselbe Builder erst einen Rechner mit Logging und, nach `withSecure()`, einen zweiten mit Logging und Secure. Der erste bleibt davon unberührt.
6. **Factory oder Builder?** Beide lösen dasselbe Problem. Die Factory ist kürzer, wenn es wenige feste Varianten gibt. Der Builder lohnt sich, wenn viele optionale Angaben dazukommen oder die Angaben nacheinander gesammelt werden.

### Composite (`Tag3_01Composite`, Commits `8ca8950` und `aa029a2`)

Einzelobjekte und Gruppen von Objekten einheitlich behandeln. Das Beispiel ist ein Baum aus Knoten (`Node`) und Blättern (`Leaf`).

1. **Das Problem:** Ein Baum besteht aus Elementen, die weitere Elemente enthalten (Ordner), und aus Elementen, die das nicht können (Dateien). Ohne Pattern müsste jeder, der den Baum benutzt, ständig unterscheiden: „Ist das ein Blatt oder ein Knoten?“
2. **Die gemeinsame Basis `AbstractNode`:** Blätter und Knoten erben beide von ihr. Wer einen `AbstractNode` in der Hand hat, muss nicht wissen, ob dahinter ein Blatt oder ein ganzer Teilbaum steckt. Sie enthält den Namen, das Elternteil, `print()` und `operator<<`.
3. **`getChildren()` bei Blättern:** Die Basisklasse liefert eine **leere Kinderliste** (ein `static`-Objekt). So kann man bei jedem Knoten ohne Typprüfung nach den Kindern fragen. Die Schleife über ein Blatt läuft einfach null Mal.
4. **Das Blatt `Leaf`:** Hat nichts Eigenes außer `print()` („Leaf: …“).
5. **Der Knoten `Node`:** Hält die Kinder als `std::vector<std::shared_ptr<AbstractNode>>`, überschreibt `getChildren()` und bietet `append(child)`. Die Kinder können Blätter oder wieder Knoten sein, deshalb ist es ein Baum beliebiger Tiefe. `append` ist nur in `Node`, nicht in der Basisklasse, denn ein Blatt kann keine Kinder aufnehmen.
6. **Das Elternteil als `weak_ptr`:** Der Elternknoten besitzt seine Kinder (`shared_ptr`), das Kind kennt den Elternknoten aber nur über einen `weak_ptr`. Mit zwei `shared_ptr` würden sich beide gegenseitig am Leben halten, der Baum würde nie freigegeben. `append` trägt den Elternknoten im Kind ein: `child->setParent(weak_from_this())`.
7. **`enable_shared_from_this`:** `AbstractNode` erbt davon, damit sich ein Knoten selbst als `shared_ptr`/`weak_ptr` ausgeben kann. Das braucht `append`. Folge: Knoten **müssen** mit `std::make_shared` angelegt werden. Liegt ein Knoten nicht in einem `shared_ptr`, liefert `weak_from_this()` einen leeren Zeiger und das Elternteil bleibt unbemerkt leer.
8. **Kopieren verboten:** Kopierkonstruktor und Zuweisung sind gelöscht. Ein Knoten ist eine Identität im Baum (hat Eltern und Kinder), eine Kopie ergäbe keinen Sinn. Knoten werden nur als `shared_ptr` weitergegeben.
9. **Der Baum in `main`:**
   ```
   Root
   +-- E1
   +-- E2
   |   +-- E2_1 (Leaf)
   |   +-- E2_2 (Leaf)
   +-- E3
       +-- E3_1
       +-- E3_2
       +-- E3_3
   ```
   `E1`, `E2`, `E3` und `E3_x` sind Knoten, nur `E2_1` und `E2_2` sind Blätter.
10. **Rekursiv durchlaufen:** `travers(node)` gibt den Knoten aus und ruft sich für jedes Kind selbst auf. Es braucht keine Fallunterscheidung: Bei einem Blatt ist die Kinderliste leer, und die Rekursion endet.

### Bank: Composite mit Iterator und Visitor (`Tag3_02Bank`, Commits `5b5acf3`, `fa44a4a`, `239346f`, `8634642` und `d7b9e3a`)

Dasselbe Composite, aber als Konten und Kontogruppen. Der Baum bekommt einen eigenen Iterator, damit man ihn mit Range-for und STL-Algorithmen durchlaufen kann, und Visitors, die etwas mit jedem Konto tun.

**Schritt 1: Umbau des Composite** (Commit `5b5acf3`)

1. **Kopie von `Tag3_01Composite`:** `AbstractNode` heißt jetzt `AbstractBankNode`, `Leaf` heißt `Konto`, `Node` heißt `KontoGruppe`.
2. **`Konto` bekommt einen Saldo:** `double saldo{0}` mit `getSaldo()` und `setSaldo()`. `print()` gibt ihn mit aus („Konto: name: E2_1 Saldo: 100“). `main` setzt die Salden mit `setSaldo()`, vor dem `append`: `E2_1` bekommt 100, `E2_2` bekommt 50.

**Schritt 2: der Iterator** (Commits `fa44a4a` als Rumpf, `239346f` ausgefüllt)

3. **Die Aufgabe:** `for (auto &knoten : *root)` soll jeden Knoten genau einmal besuchen, in **Pre-order** (erst der Knoten, dann seine Kinder von links nach rechts, jedes Kind mit seinem ganzen Teilbaum). Für den Baum aus `main` ist das `Root E1 E2 E2_1 E2_2 E3 E3_1 E3_2 E3_3`. Der Iterator soll auch nur einen **Teilbaum** durchlaufen können, `e3->ausgabe()` besucht E3 und seine Kinder, aber nicht Root, E1 oder E2.
4. **Warum anders als bei `Integers`:** Beim Array-Iterator (`Tag2_03Iterator`) ist der Iterator ein Zeiger und `++` erhöht ihn um eins. Ein Baum hat kein „nächstes Element im Speicher“. Der Iterator muss selbst ausrechnen, welcher Knoten als Nächstes kommt. Zwei übliche Wege: ein `std::stack` mit den noch nicht besuchten Knoten, oder (hier) die **Eltern-Zeiger**, die der Baum ohnehin hat. Der Eltern-Weg braucht keinen Stack und kaum Zustand.
5. **Aufbau:** `AbstractBankNode` bietet `begin()` und `end()` an. Dadurch ist **jeder Knoten ein Container**: Ein Konto durchläuft nur sich selbst, eine Gruppe ihren Teilbaum. `begin()` ist `Iterator(shared_from_this())`, der Iterator startet beim Knoten, auf dem `begin()` aufgerufen wurde. `end()` ist ein Iterator ohne Knoten (`nullptr`), ein Wächterwert. `==` und `!=` vergleichen nur den aktuellen Knoten.
6. **Der Zustand des Iterators:**

   | Feld | Bedeutung |
   |------|-----------|
   | `current_node` | Der Knoten, auf dem der Iterator steht (`shared_ptr`). `nullptr` heißt Ende. |
   | `depth` | Die Ebene **relativ zum Startknoten**: 0 ist der Startknoten, 1 seine Kinder und so weiter. `-1` heißt Ende. |
   | `parent_node` | Hilfsvariable für den laufenden `++`-Schritt. |

   `depth` ist der Kern der Lösung. Ohne ihn wüsste der Iterator nicht, wo der Teilbaum aufhört.
7. **Der Schritt `++` in vier Regeln:**
   1. Hat der aktuelle Knoten Kinder? Dann zum ersten Kind (eine Ebene tiefer, `depth` +1).
   2. Sonst: Gibt es ein nächstes Geschwister? Dann dorthin (gleiche Ebene).
   3. Sonst: eine Ebene hoch (`depth` −1) und Regel 2 erneut stellen. Das wiederholt sich in einer Schleife.
   4. Wird `depth` dabei 0, ist der Startknoten erreicht, und der Lauf ist zu Ende (`the_end()`).
8. **Die Hilfsmethoden:** `get_next_child()` führt die vier Regeln aus. `get_first_child_of_parent()`, `get_next_sibling()`, `go_up_to()` und `go_down_to()` sind die einzelnen Schritte. `get_parent()` holt das Elternteil aus dem `weak_ptr` (`lock()`).
9. **Wie `find_next_sibling()` das Geschwister findet:** Die Methode läuft durch die Kinderliste des Elternteils und merkt sich in `found`, dass sie den aktuellen Knoten gerade gesehen hat. Der **nächste** Eintrag ist dann das gesuchte Geschwister. Ist der aktuelle Knoten der letzte, bleibt `found` am Ende wahr, aber es kommt kein weiterer Eintrag, und die Methode liefert `false`. Zuerst wird `found` geprüft, erst dann neu gesetzt. Umgekehrt träfe man den aktuellen Knoten selbst. `depth` bleibt dabei gleich.
10. **Der Schutz am Startknoten:** `get_next_sibling()` sucht nur, wenn `depth > 0` ist. Beim Startknoten gibt es keine Geschwister, dort ist Schluss. Deshalb endet ein Teilbaum am eigenen Wurzelknoten, auch wenn der Knoten im großen Baum Geschwister hat.
11. **Der Lauf von Hand** (Start bei `Root`):

    | von | Regel | nach | `depth` |
    |-----|-------|------|---------|
    | – | `begin()` | Root | 0 |
    | Root | hat Kinder → erstes Kind | E1 | 1 |
    | E1 | keine Kinder, Geschwister E2 | E2 | 1 |
    | E2 | hat Kinder → erstes Kind | E2_1 | 2 |
    | E2_1 | Geschwister E2_2 | E2_2 | 2 |
    | E2_2 | kein Geschwister → hoch zu E2, dort Geschwister E3 | E3 | 1 |
    | E3 | hat Kinder → erstes Kind | E3_1 | 2 |
    | E3_1, E3_2 | Geschwister | E3_3 | 2 |
    | E3_3 | kein Geschwister → hoch zu E3 (1), dort keins → hoch zu Root (0) | Ende | -1 |

12. **Sonderfälle:** Ausprobiert mit einem Testbaum `R` (Kinder: leere Gruppe `A`, `B` mit Konto `K`, `C` mit Konto `L`): Ab `R` kommt `R A B K C L`, ab `B` kommt `B K`, ab dem Blatt `K` nur `K`, ab der leeren Gruppe `A` nur `A`. Eine leere Gruppe mitten im Baum (wie `E1`) wird einfach übersprungen.
13. **Die Aliase und die Kategorie:** Wie bei `Integers` stehen `iterator_category`, `difference_type`, `value_type`, `pointer` und `reference` im Iterator. Die Kategorie ist `std::forward_iterator_tag`, nur vorwärts. Der Konstruktor `Iterator(pointer ptr = nullptr)` ist zugleich Standardkonstruktor, wie ihn ein Forward-Iterator braucht.
14. **`ausgabe()` mit dem Iterator:** Die alte rekursive Fassung steht als Kommentar daneben:
    ```cpp
    auto ausgabe() -> void {
        for (auto &knoten : *this) {
            std::cout << knoten << std::endl;
        }
    }
    ```
    Sie ist nicht mehr `const`, weil `begin()` nicht-const ist.
15. **Nutzung in `main`:** Range-for (`for (auto &knoten : *root)`) und `std::for_each(root->begin(), root->end(), [](const AbstractBankNode &knoten) {...})` liefern dieselbe Reihenfolge.

**Schritt 3: der Visitor** (Commits `8634642` und `d7b9e3a`)

16. **Die Idee:** Neue Operationen auf allen Konten (ausgeben, summieren, verzinsen) sollen dazukommen, ohne die Knotenklassen jedes Mal zu ändern. Der Iterator liefert die Knoten, der Visitor entscheidet pro Typ (`Konto` oder `KontoGruppe`), was passiert.
17. **Das Interface `konto_visitor`:** Hat `visit(Konto &)` und `visit(KontoGruppe &)`, dazu zwei Hooks: `init()` vor dem Durchlauf und `dispose()` danach. Sie erlauben Visitors mit Zustand, etwa eine Summe, die vor dem Start auf 0 gesetzt und am Ende ausgegeben wird.
18. **Die Basisklasse `abstract_konto_visitor`:** Alle vier Methoden sind leer. Ein konkreter Visitor überschreibt nur, was ihn interessiert, zum Beispiel ignoriert ein Konten-Visitor die Gruppen.
19. **Double Dispatch:** `AbstractBankNode` hat die rein virtuelle Methode `accept(Visitor &)`. `Konto` und `KontoGruppe` überschreiben sie mit `visitor.visit(*this)`. Erst dort ist der konkrete Typ bekannt, und der Compiler wählt die passende `visit`-Überladung.
20. **`iterate(visitor)`:** Verbindet Iterator und Visitor: `init()`, dann `accept()` für jeden Knoten des Teilbaums, dann `dispose()`. Dasselbe geht ab jedem Knoten, `e2->iterate(v)` besucht nur den Teilbaum von E2.
21. **Vier Visitors:**
    - `PrintVisitor` gibt jeden Knoten aus.
    - `KontoGruppenSaldenVisitor` summiert die Salden aller Konten im Teilbaum. `init()` setzt auf 0, `dispose()` gibt `Summe: …` aus.
    - `WeltspartagVisitor` schreibt jedem Konto 5 Euro gut.
    - `ZinsenVisitor` bekommt den Zinssatz im Konstruktor (in Prozent, `ZinsenVisitor{2.5}`) und erhöht jeden Saldo um diesen Satz.
22. **Ergebnis in `main`:**

    | Schritt | E2_1 | E2_2 | Summe |
    |---------|------|------|-------|
    | Start | 100 | 50 | 150 (Root und E2) |
    | Weltspartag | 105 | 55 | 160 |
    | 2,5 % Zinsen | 107.625 | 56.375 | 164 |

23. **Namespaces:** Die Knoten liegen in `composite`, die Visitors in `composite::visitor`. `konto_visitor.h` deklariert `Konto` und `KontoGruppe` nur vorab, damit kein zirkulärer `#include` entsteht.

**Was es kostet**
24. **Der Visitor:** Kommt ein neuer Knotentyp hinzu, muss das Interface und damit jeder Visitor erweitert werden. Dafür lassen sich neue Operationen ergänzen, ohne die Knoten zu ändern.
25. **Der Iterator:** Pro Schritt wird das nächste Geschwister linear gesucht. Bei sehr vielen Kindern in einer Gruppe wird der ganze Durchlauf langsam (quadratisch). Der Baum darf während des Durchlaufs nicht verändert werden. Es gibt nur diesen veränderbaren Iterator, keinen `const_iterator`. Die Reihenfolge ist fest (Pre-order), Post-order oder Breitendurchlauf wären weitere Iteratoren.

### Facade (`Tag3_03Facade`, Commits `d7b9e3a` und `1f85cef`)

Eine einfache Schnittstelle vor einem komplizierten Untersystem. Das Beispiel liest eine Tabelle aus einer (simulierten) Datenbank. Dazu sind fünf Klassen nötig, die Fassade `facade::Table` macht daraus ein einziges Objekt.

1. **Das Untersystem (`db`):** Wie bei JDBC sind es mehrere Klassen, die man in fester Reihenfolge verbindet:
   - `DriverManager::getConnection(url, user, password)` liefert eine `Connection`,
   - `Connection::createStatement()` liefert ein `Statement`,
   - `Statement::executeQuery(sql)` liefert ein `ResultSet`,
   - `ResultSet::getMetaData()` liefert die `ResultSetMetaData` mit Spaltenanzahl und -namen,
   - `ResultSet::next()` und `getString(spaltenname)` lesen Zeile für Zeile.
2. **Die Datenbank ist simuliert:** `Database` liest `data/tbl_personen.csv` (Trennzeichen `;`, erste Zeile sind die Spaltennamen, 200 Personen). Sie gehört nicht zum Pattern, sie macht nur das Beispiel lauffähig. Der Pfad kommt aus CMake (`DATA_FILE`), das Programm läuft also aus jedem Ordner. `Statement` versteht nur `select * from tbl_personen`, `DriverManager` prüft nur den Benutzer `sa`. Alles andere wirft eine Ausnahme.
3. **Das Problem, `ohneFassade()` in `main`:** Der Aufrufer muss das Untersystem selbst bedienen. Dabei gibt es drei Stolpersteine:
   - **Reihenfolge:** Connection → Statement → ResultSet → MetaData, jede Stufe braucht die vorige.
   - **Spalten zählen ab 1** (`getColumnName(1)` ist die erste Spalte).
   - **Aufräumen:** Alles muss in umgekehrter Reihenfolge wieder freigegeben werden. Hier übernehmen das die Destruktoren der `unique_ptr`.
   Jeder, der eine Tabelle lesen will, schreibt diesen Block neu, und jede Änderung am Untersystem betrifft alle diese Stellen.
4. **Die Fassade `facade::Table`:** Sie bietet nur, was der Aufrufer braucht:
   ```cpp
   facade::Table table{"select * from tbl_personen"};
   while (table.next()) {
       for (int i = 0; i < table.getColumnCount(); ++i) {
           std::cout << table.getString(i);
       }
   }
   ```
   `getColumnCount()`, `getColumnName(i)`, `next()` und `getString(spalte)`, wahlweise mit dem Spaltenindex oder dem Spaltennamen (`getString("last_name")`). Der Aufrufer kennt kein `Connection`, kein `Statement` und kein `ResultSet`.
5. **Zählung ab 0:** Die Fassade zählt Spalten wie in C++ üblich ab 0 und rechnet intern mit `i + 1` auf das Untersystem um. Der Stolperstein ist damit an einer Stelle versteckt.
6. **Lazy Initialization:** Der Konstruktor merkt sich nur den SQL-Text. Verbindung, Statement, ResultSet und MetaData entstehen erst beim ersten Gebrauch. Jede private Methode (`getConnection()`, `getStatement()`, `getResultSet()`, `getResultSetMetaData()`) legt an, was sie braucht, und ruft dazu die vorherige auf. Die Kette läuft also rückwärts: Wer die Spaltennamen will, löst Statement und Verbindung automatisch aus.
7. **Besitz und Zugriff:** Die Fassade **besitzt** Connection, Statement und ResultSet als `std::unique_ptr`-Member. Die privaten `getXxx()`-Methoden geben nur eine **Referenz** zurück (`db::ResultSet &`). Ein `unique_ptr` stünde für „Besitz abgeben“, und die Fassade soll ihre Teile behalten. Aus einer Referenz lässt sich kein `unique_ptr` machen, weil jemand anderes Besitzer ist. Die Metadaten sind ein `std::optional<db::ResultSetMetaData>`, ein Wertobjekt ohne Heap.
8. **RAII, Aufräumen im Destruktor:** `Table` hat keinen eigenen Destruktor-Code, nur den Standard. C++ zerstört die Member in **umgekehrter Reihenfolge der Deklaration**: erst die Zeile und die Metadaten, dann `resultSet`, dann `statement`, zuletzt `connection`. Deshalb stehen die Member in genau dieser Reihenfolge, mit einem Kommentar. Das ResultSet darf nie länger leben als die Verbindung, aus der es kommt.
9. **Zeile in einer Map:** `next()` kopiert die aktuelle Zeile in eine `std::map<std::string, std::string>` (Spaltenname → Wert, `exchangeData()`). So kann man denselben Wert mehrfach lesen. `getString(i)` schlägt dazu den Spaltennamen nach und liest aus der Map.
10. **Fehler gehen durch:** Die Fassade fängt nichts ab. Eine unbekannte Tabelle löst im `Statement` eine Ausnahme aus, die beim Aufrufer ankommt. Im Beispiel passiert das erst beim ersten `next()`, weil die Abfrage verzögert ausgeführt wird.
11. **`main`:** Zuerst `ohneFassade()`, dann `mitFassade()` mit identischer Ausgabe (die Kopfzeile und 200 Personen). Danach werden mit der Fassade alle Zeilen gezählt und der letzte Nachname über den Spaltennamen gelesen (200 Zeilen, `Wrintmore`). Zuletzt zeigt der Fehlerfall `select * from gibt_es_nicht` die Meldung „nicht unterstützte Abfrage“.
12. **Was die Fassade nicht ist:** Sie ist kein neues Untersystem und sperrt das alte nicht ab. Wer mehr braucht (Transaktionen, Prepared Statements), kann weiter direkt auf `db` zugreifen. Sie ist auch kein Adapter: Ein Adapter passt eine vorhandene Schnittstelle an eine andere an, eine Fassade macht eine vorhandene Schnittstelle **einfacher**. Die Kosten: Die Fassade kann nur das, was ihre Autoren eingebaut haben. `Table` ist außerdem nicht kopierbar, weil sie ihre Teile besitzt.
