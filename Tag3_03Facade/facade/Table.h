//
// Created by JoachimWagner on 09.12.2026.
//

#pragma once
#include <map>
#include <memory>
#include <optional>
#include <string>
#include "../db/Connection.h"
#include "../db/DriverManager.h"
#include "../db/ResultSet.h"
#include "../db/ResultSetMetaData.h"
#include "../db/Statement.h"
/**
     * Die Fassade. Hinter ihr steckt ein Untersystem aus fünf Klassen
     * (DriverManager, Connection, Statement, ResultSet, ResultSetMetaData),
     * die man in der richtigen Reihenfolge verbinden muss, deren Spalten ab 1
     * gezählt werden und die man alle wieder freigeben muss.
     *
     * Table bietet dafür eine schmale Schnittstelle:
     *   Table table{"select ..."};
     *   while (table.next()) { ... table.getString(i) ... }
     * Der Aufrufer kennt kein Connection, kein Statement und kein ResultSet.
     *
     * Die Teile werden erst beim ersten Gebrauch angelegt (Lazy Initialization):
     * Jeder getXxx() erzeugt, was er braucht, und damit alles, wovon er abhängt.
     *
     * Das Aufräumen übernimmt der Destruktor (RAII).
     */

/* jede gelesene zeile in einer map speichern, damit der wert einer spalte mehrfach gelesen werden kann */
namespace facade {
    class Table {
    public:
        Table(const std::string& sql): sql_{sql} {};
        virtual ~Table() = default;

        // Spalten werden hier ab 0 gezählt, wie in C++ üblich (das Untersystem zählt ab 1).
        auto getColumnName(int i) -> const std::string & {
            return "";
        }

        auto getString(int column) -> std::string {
            return "";
        }

        auto getString(const std::string &name) -> std::string {
            return "";
        }

        auto getColumnCount() -> int {

            return 0;
        }

        // Geht zur nächsten Zeile und legt ihre Werte ab. false, wenn keine mehr da ist.
        auto next() -> bool {

            return true;
        }

    private:


        const std::string sql_;


    };
} // facade
