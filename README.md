# tkms-design-pattern-dezember-2026

## Seminarverlauf

| Tag | Ordner | Pattern | Kategorie | Beispiel |
|-----|--------|---------|-----------|----------|
| 1 | `tag1_01decorator` | Decorator | Strukturmuster | Taschenrechner mit Logging und Zugriffsschutz |
| 1 | `Tag1_01Factory` | Factory (Simple Factory mit Optionen) | Erzeugungsmuster | Fabrik baut die Decorator-Kette |
| 1 | `Tag1_02Singlteon` | Singleton | Erzeugungsmuster | Meyers-Singleton |
| 1 | `Tag1_03FlyWeight` | Flyweight | Strukturmuster | Zeichen mit Attribut „fett" |
| 1 | `Tag1_04Visitor` | Visitor | Verhaltensmuster | Mitarbeiter einer Firma |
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
