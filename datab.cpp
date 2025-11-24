#include <iostream>
#include <sqlite3.h>
#include <string>

// Global pointer to the SQLite database connection
sqlite3* db;

/**
 * @brief Opens or creates an SQLite database connection.
 * @param db_filename The name of the database file.
 * @return 0 on success, -1 on failure.
 */
int openDatabase(const std::string& db_filename) {
    // sqlite3_open returns an integer status code.
    int exit = sqlite3_open(db_filename.c_str(), &db);

    if (exit != SQLITE_OK) {
        std::cerr << "Error opening database: " << sqlite3_errmsg(db) << std::endl;
        // The sqlite3* pointer might be non-NULL even on error, so we close it
        // to free resources if necessary.
        if (db) {
            sqlite3_close(db);
        }
        return -1;
    } else {
        std::cout << "Successfully opened/created database: " << db_filename << std::endl;
        return 0;
    }
}

/**
 * @brief Closes the SQLite database connection.
 */
void closeDatabase() {
    if (db) {
        sqlite3_close(db);
        std::cout << "Database connection closed." << std::endl;
    }
}

int main() {
    const std::string db_file = "project.db";

    // 1. Open the database connection
    if (openDatabase(db_file) == 0) {
        // Here you would add code to create tables, insert data, execute queries, etc.
        std::cout << "Database operations would go here..." << std::endl;
    }

    // 2. Close the connection
    closeDatabase();

    return 0;
}