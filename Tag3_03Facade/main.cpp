// Facade (Fassade): Eine einfache Schnittstelle für ein kompliziertes Untersystem.
//
// Das Untersystem (Namespace db) ist eine kleine Datenbank-Schnittstelle: Um eine Tabelle
// zu lesen, braucht man DriverManager, Connection, Statement, ResultSet und
// ResultSetMetaData.

#include <iomanip>
#include <iostream>
#include "db/Connection.h"
#include "db/DriverManager.h"
#include "db/ResultSet.h"
#include "db/ResultSetMetaData.h"
#include "db/Statement.h"

namespace {
    constexpr int SPALTENBREITE = 40;
    constexpr int ANZAHL_ZEILEN = 5;   // Die Tabelle hat 200 Zeilen, hier reichen die ersten.
}

// Ohne Fassade: Der Aufrufer muss das Untersystem selbst bedienen.
auto ohneFassade() -> void {
    auto connection = db::DriverManager::getConnection("db:c:/tmp/db/tkms", "sa", "");
    auto statement = connection->createStatement();
    auto resultSet = statement->executeQuery("select * from tbl_personen");
    const db::ResultSetMetaData metaData = resultSet->getMetaData();

    // Spalten zählen ab 1!
    for (int i = 1; i <= metaData.getColumnCount(); ++i) {
        std::cout << std::left << std::setw(SPALTENBREITE) << metaData.getColumnName(i);
    }
    std::cout << "\n";
    while (resultSet->next()) {
        for (int i = 1; i <= metaData.getColumnCount(); ++i) {
            std::cout << std::left << std::setw(SPALTENBREITE) << resultSet->getString(metaData.getColumnName(i));
        }
        std::cout << "\n";
    }
    /*for (int zeile = 0; zeile < ANZAHL_ZEILEN && resultSet->next(); ++zeile) {
        for (int i = 1; i <= metaData.getColumnCount(); ++i) {
            std::cout << std::left << std::setw(SPALTENBREITE) << resultSet->getString(metaData.getColumnName(i));
        }
        std::cout << "\n";
    }*/
    // Aufräumen übernehmen hier die Destruktoren (rückwärts: ResultSet, Statement, Connection).
}

auto main() -> int {
    std::cout << "--- Ohne Fassade ---\n";
    ohneFassade();
    return 0;
}
