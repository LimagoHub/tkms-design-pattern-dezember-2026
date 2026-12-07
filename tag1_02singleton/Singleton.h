//
// Created by JoachimWagner on 07.12.2026.
//

#pragma once
#include <iostream>
#include <string>

/**
 * Singleton nach Meyers: genau eine Instanz, lazy erzeugt, thread-sicher.
 *
 * Die Bausteine:
 *  1. privater Konstruktor      -> niemand außerhalb kann Instanzen erzeugen
 *  2. Kopieren/Verschieben weg  -> niemand kann die Instanz duplizieren
 *  3. statische Zugriffsmethode -> einziger Weg zur Instanz
 */
class Singleton {
public:
    // Zugriff. Rückgabe als Referenz (nicht als Zeiger): Es gibt keinen
    // nullptr-Fall, und niemand kann versehentlich "delete" aufrufen.
    static Singleton &instance() {
        // Eine lokale static-Variable wird beim ersten Aufruf erzeugt (lazy).
        // Seit C++11 garantiert der Standard dafür Thread-Sicherheit
        // ("magic statics"): Es ist kein Mutex und kein Double-Checked-Locking nötig.
        static Singleton instance;
        return instance;
    }

    Singleton(const Singleton &) = delete;
    Singleton &operator=(const Singleton &) = delete;
    Singleton(Singleton &&) = delete;
    Singleton &operator=(Singleton &&) = delete;

    // Beispiel-Funktion. Zustand (counter_) zeigt: Alle Aufrufer teilen dasselbe Objekt.
    void log(const std::string &message) {
        ++counter_;
        std::cout << "#" << counter_ << " " << message << "\n";
    }

    int count() const { return counter_; }
private:
    Singleton() { std::cout << "Singleton wird erzeugt\n"; }
    ~Singleton() = default;

    int counter_{0};
};
