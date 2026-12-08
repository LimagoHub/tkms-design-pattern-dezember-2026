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
| 3 | `Tag3_02Composite` | Composite | Strukturmuster | Baum aus Knoten und Blättern |
| 3 | `Tag3_03Bank` | Composite + Iterator + Visitor | Struktur-/Verhaltensmuster | Konten und Kontogruppen |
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
2. **Drei Rollen:** Das `Schwein` ist der Originator, es erzeugt und liest Mementos. Das Memento ist der Schnappschuss. `main` ist der Caretaker, es bewahrt das Memento nur auf.
3. **Das Interface `SchweineMemento`:** Absichtlich ohne Methoden, mit virtuellem Destruktor. Der Caretaker sieht nur diesen Typ und kann nichts auslesen.
4. **Das echte Memento `MySchweineMemento`:** Eine private, im `Schwein` verschachtelte Klasse. Sie speichert Name und Gewicht in `const`-Feldern, ein Memento ist ein unveränderlicher Schnappschuss. Nur das Schwein kennt den Typ.
5. **Sichern und Wiederherstellen:** `getMemento()` gibt ein `std::shared_ptr<SchweineMemento>` mit dem aktuellen Zustand zurück. `setMemento()` wandelt es mit `std::dynamic_pointer_cast` in den echten Typ um. Ist das nicht möglich, weil das Memento nicht von einem Schwein stammt, wirft es `std::invalid_argument`. Sonst werden Name und Gewicht zurückgesetzt.
6. **`main`:** Das Schwein wird ausgegeben, `getMemento()` merkt den Zustand, `fuettern()` ändert das Gewicht, `setMemento()` stellt den alten Zustand wieder her.
7. **Verbindung zum Command:** Dasselbe Prinzip steckt jetzt im Rechner von `Tag2_02Command`. Dort sichert `AbstractCommand` vor jeder Änderung ein Memento und macht damit Undo möglich.

### Iterator (`Tag2_03Iterator`, Commit `d971133`)

Ein eigener Container, den man durchlaufen kann, ohne zu wissen, wie er die Elemente speichert.

1. **Das Problem:** Der Aufrufer soll die Elemente eines Containers der Reihe nach besuchen, ohne dessen Aufbau zu kennen. Heute ist es ein Array, morgen vielleicht eine Liste.
2. **Das Pattern steckt in der Sprache:** In C++ ist der Iterator fest eingebaut. Wer `begin()` und `end()` mit passenden Iteratoren anbietet, kann den Container mit Range-for, mit klassischen Schleifen und mit allen STL-Algorithmen benutzen (`std::for_each`, `std::accumulate` und andere). Ein eigenes Iterator-Interface wie in anderen Sprachen ist nicht nötig.
3. **Der Container `Integers`:** Er hält ein festes Array mit zehn `int`. Das Array ist `private`, von außen kommt man nur über die Iteratoren heran.
4. **Der Iterator als Vorlage:** `Iterator<T>` ist ein verschachteltes Klassen-Template, damit ein Code für zwei Fälle reicht: `Iterator<int>` liest und ändert Elemente, `Iterator<const int>` liest nur. Öffentlich sind nur die Aliase `iterator` und `const_iterator`.
5. **Operationen:** `operator*` liefert das Element, `operator->` den Zeiger darauf. `operator++` gibt es als Prefix und als Postfix (das `int` im Parameter ist nur ein Kennzeichen). `==` und `!=` sind als `friend` im Iterator definiert und vergleichen die Zeiger.
6. **Die fünf Aliase:** `iterator_category`, `difference_type`, `value_type`, `pointer` und `reference`. Die STL-Algorithmen lesen daran ab, was der Iterator kann. Die Basisklasse `std::iterator` ist seit C++17 veraltet, deshalb stehen sie im Iterator selbst.
7. **Kategorie:** Der Iterator ist ein Forward-Iterator, er läuft nur vorwärts und lässt sich mehrfach durchlaufen. Die Kommentare im Code ordnen ihn ein: Input, Output, Forward, Bidirectional, Random Access.
8. **`begin()` und `end()`:** Je einmal für den veränderbaren und einmal für den `const`-Container. `end()` zeigt hinter das letzte Element, das ist die Konvention der STL. So braucht es kein `const_cast`.
9. **`main`:** Vier Wege über denselben Container: Range-for schreibend (`auto &`), Range-for lesend (`auto const &`), klassische Schleife mit `++iter` (so übersetzt der Compiler Range-for) und `std::for_each` mit einem Lambda. Am Ende summiert `std::accumulate` über einen `const Integers &`: 10 mal 101 ergibt 1010.

### Template Method (`Tag2_04Template`, Commit `52fe180`)

Ein Datei-Prozessor liest eine Textdatei Zeichen für Zeichen und reicht jedes Zeichen an beliebige Zähler weiter. Die Zähler legen den Ablauf gemeinsam fest, nur das Zählen selbst unterscheidet sie.

1. **Das Problem:** Zeichen zählen und Zeilen zählen laufen fast gleich ab: auf null setzen, jedes Zeichen prüfen, am Ende das Ergebnis ausgeben. Nur die Prüfung ist verschieden. Dieser gemeinsame Rahmen soll nur einmal geschrieben stehen.
2. **Das Interface `CharacterHandler`:** Es hat drei Operationen: `init()`, `process(char)` und `dispose()`. Der Ablauf ist: einmal `init()`, dann `process()` für jedes Zeichen, am Ende `dispose()`.
3. **Der Aufrufer `FileProcessor`:** `addHandler()` nimmt beliebig viele `CharacterHandler` entgegen, als `std::reference_wrapper` im Vektor, ohne Besitz. `run()` öffnet die Datei, ruft bei allen `init()`, gibt jedes gelesene Zeichen an alle weiter und ruft am Ende `dispose()`. Lässt sich die Datei nicht öffnen, gibt er eine Fehlermeldung aus. Der Prozessor kennt keinen konkreten Zähler.
4. **Die Template Method `AbstractCounter`:** `init()` und `dispose()` sind `final`. `init()` setzt den Zähler auf null. `dispose()` gibt den Namen des Zählers und seinen Stand aus. Bei jedem Zähler laufen sie gleich ab und lassen sich nicht überschreiben. `process()` bleibt für die Unterklassen offen. Die geschützte Methode `incrementCounter()` zählt eins hoch.
5. **Der Name des Zählers:** `typeid(*this)` liefert den Typ des tatsächlichen Objekts, nicht den der Basisklasse. Wie `type_info::name()` aussieht, hängt vom Compiler ab. MSVC liefert lesbaren Text, GCC und Clang liefern einen verschlüsselten Namen wie `N9processor11LineCounterE`. Deshalb entscheidet der Präprozessor mit `#if defined(__GNUC__)`: Dort macht `abi::__cxa_demangle` wieder Text daraus, sonst wird der Name unverändert benutzt.
6. **Die konkreten Zähler:** `CharacterCounter` ruft bei jedem Zeichen `incrementCounter()` auf. `LineCounter` ruft es nur bei einem `
` auf. Mehr steht in diesen Klassen nicht: `process()` ist der variable Teil.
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
