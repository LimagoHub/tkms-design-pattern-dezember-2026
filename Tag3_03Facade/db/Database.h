#pragma once

#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace db {

    /**
     * Ersatz für eine echte Datenbank: Eine Tabelle, die aus einer CSV-Datei
     * (Trennzeichen ";", erste Zeile = Spaltennamen) gelesen wird.
     * Sie gehört nicht zum Pattern. Sie macht das Beispiel lauffähig, ohne eine
     * Datenbankbibliothek einzubinden.
     */
    class Database {
    public:
        using Row = std::vector<std::string>;

        static auto load(const std::string &filename) -> std::shared_ptr<const Database> {
            std::ifstream in(filename);
            if (!in.is_open()) {
                throw std::runtime_error("Datenbank: Datei nicht lesbar: " + filename);
            }
            auto database = std::shared_ptr<Database>(new Database());
            std::string line;
            bool header = true;
            while (std::getline(in, line)) {
                if (!line.empty() && line.back() == '\r') line.pop_back();
                if (line.empty()) continue;
                Row cells = split(line);
                if (header) {
                    database->columns = std::move(cells);
                    header = false;
                } else {
                    database->rows.push_back(std::move(cells));
                }
            }
            return database;
        }

        auto getColumns() const -> const Row & { return columns; }
        auto getRows() const -> const std::vector<Row> & { return rows; }

    private:
        Database() = default;

        static auto split(const std::string &line) -> Row {
            Row cells;
            std::istringstream stream(line);
            std::string cell;
            while (std::getline(stream, cell, ';')) {
                cells.push_back(cell);
            }
            return cells;
        }

        Row columns;
        std::vector<Row> rows;
    };

} // namespace db
