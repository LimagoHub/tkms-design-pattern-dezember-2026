cmake_minimum_required(VERSION 4.4)
project(Tag3_03Facade)

set(CMAKE_CXX_STANDARD 17)

add_executable(Tag3_03Facade main.cpp
        db/Database.h
        db/ResultSetMetaData.h
        db/ResultSet.h
        db/Statement.h
        db/Connection.h
        db/DriverManager.h
        facade/Table.h)

# Pfad zur Beispieldatei: unabhängig davon, aus welchem Ordner das Programm gestartet wird.
target_compile_definitions(Tag3_03Facade PRIVATE
        DATA_FILE="${CMAKE_CURRENT_SOURCE_DIR}/data/tbl_personen.csv")
