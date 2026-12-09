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
            return getResultSetMetaData().getColumnName(i + 1);
        }

        auto getString(int column) -> std::string {
            return getString(getColumnName(column));
        }

        auto getString(const std::string &name) -> std::string {

            return getZeile().at(name);
        }

        auto getColumnCount() -> int {
            if (columnCount == -1) {
                columnCount = getResultSetMetaData().getColumnCount();
            }
            return columnCount;
        }

        // Geht zur nächsten Zeile und legt ihre Werte ab. false, wenn keine mehr da ist.
        auto next() -> bool {
            if (!getResultSet().next()) {
                return false;
            }
            exchangeData();
            return true;
        }

    private:
        // Kopiert die aktuelle Zeile aus dem ResultSet in die Map (Spaltenname -> Wert).
        auto exchangeData() -> void {
            for (int column = 0; column < getColumnCount(); ++column) {
                getZeile()[getColumnName(column)] = getResultSet().getString(getColumnName(column));
            }
        }

        auto getConnection() -> db::Connection & {

            if (!connection) {
                connection = db::DriverManager::getConnection(CONNECTION_STRING, "sa", "");
            }
            return *connection;
        }

        auto getStatement() -> db::Statement & {
            if (!statement) {
                statement = getConnection().createStatement();
            }
            return *statement;
        }

        auto getResultSet() -> db::ResultSet & {
            if (!resultSet) {
                resultSet = getStatement().executeQuery(sql_);
            }
            return *resultSet;
        }

        auto getResultSetMetaData() -> const db::ResultSetMetaData & {
            if (!resultSetMetaData) {
                resultSetMetaData = getResultSet().getMetaData();
            }
            return *resultSetMetaData;
        }

        auto getZeile() -> std::map<std::string, std::string> & {
            for (int column = 0; column < getColumnCount(); ++column) {
                getZeile()[getColumnName(column)] = "/*Empty*/";
            }
            return zeile;
        }

        static constexpr const char *CONNECTION_STRING = "db:c:/tmp/db/tkms";

        const std::string sql_;

        // Reihenfolge wichtig: Der Destruktor räumt rückwärts auf. Zuerst das
        // ResultSet, dann das Statement, zuletzt die Verbindung.
        std::unique_ptr<db::Connection> connection;
        std::unique_ptr<db::Statement> statement;
        std::unique_ptr<db::ResultSet> resultSet;
        std::optional<db::ResultSetMetaData> resultSetMetaData;
        std::map<std::string, std::string> zeile;
        int columnCount{-1};
    };
} // facade
