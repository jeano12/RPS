#include "database.h"
#include "sqlite3.h"

#include <iostream>
#include <sstream>

static sqlite3* currentDb = nullptr;
static std::string currentDatabasePath = "tp3.db";

static bool executeSql(const char* sql) {
    if (currentDb == nullptr) {
        return false;
    }

    char* errorMessage = nullptr;
    int result = sqlite3_exec(currentDb, sql, nullptr, nullptr, &errorMessage);

    if (result != SQLITE_OK) {
        if (errorMessage != nullptr) {
            std::cout << "SQLite error: " << errorMessage << std::endl;
            sqlite3_free(errorMessage);
        }
        return false;
    }

    return true;
}

bool initializeDatabase(const std::string& databasePath) {
    currentDatabasePath = databasePath;

    if (currentDb != nullptr) {
        sqlite3_close(currentDb);
        currentDb = nullptr;
    }

    int result = sqlite3_open(currentDatabasePath.c_str(), &currentDb);

    if (result != SQLITE_OK) {
        std::cout << "Erreur ouverture base de donnees: "
            << sqlite3_errmsg(currentDb) << std::endl;
        return false;
    }

    executeSql("PRAGMA foreign_keys = ON;");
    executeSql("PRAGMA journal_mode = WAL;");
    executeSql("PRAGMA synchronous = NORMAL;");

    const char* createUsersTable =
        "CREATE TABLE IF NOT EXISTS users ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "login TEXT UNIQUE NOT NULL,"
        "password TEXT NOT NULL"
        ");";

    const char* createArraysTable =
        "CREATE TABLE IF NOT EXISTS arrays ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "user_id INTEGER NOT NULL,"
        "original_array TEXT NOT NULL,"
        "sorted_array TEXT NOT NULL,"
        "created_at TEXT DEFAULT CURRENT_TIMESTAMP,"
        "FOREIGN KEY(user_id) REFERENCES users(id)"
        ");";

    if (!executeSql(createUsersTable)) {
        return false;
    }

    if (!executeSql(createArraysTable)) {
        return false;
    }

    return true;
}

void closeDatabase() {
    if (currentDb != nullptr) {
        sqlite3_close(currentDb);
        currentDb = nullptr;
    }
}

bool beginTransaction() {
    return executeSql("BEGIN TRANSACTION;");
}

bool commitTransaction() {
    return executeSql("COMMIT;");
}

bool rollbackTransaction() {
    return executeSql("ROLLBACK;");
}

bool addUser(const std::string& login, const std::string& password) {
    if (currentDb == nullptr) {
        return false;
    }

    const char* sql = "INSERT INTO users (login, password) VALUES (?, ?);";
    sqlite3_stmt* statement;

    int result = sqlite3_prepare_v2(currentDb, sql, -1, &statement, nullptr);

    if (result != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(statement, 1, login.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(statement, 2, password.c_str(), -1, SQLITE_TRANSIENT);

    result = sqlite3_step(statement);

    sqlite3_finalize(statement);

    return result == SQLITE_DONE;
}

int getUserId(const std::string& login, const std::string& password) {
    if (currentDb == nullptr) {
        return -1;
    }

    const char* sql = "SELECT id FROM users WHERE login = ? AND password = ?;";
    sqlite3_stmt* statement;

    int result = sqlite3_prepare_v2(currentDb, sql, -1, &statement, nullptr);

    if (result != SQLITE_OK) {
        return -1;
    }

    sqlite3_bind_text(statement, 1, login.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(statement, 2, password.c_str(), -1, SQLITE_TRANSIENT);

    int userId = -1;

    if (sqlite3_step(statement) == SQLITE_ROW) {
        userId = sqlite3_column_int(statement, 0);
    }

    sqlite3_finalize(statement);

    return userId;
}

bool saveArray(
    int userId,
    const std::vector<int>& originalArray,
    const std::vector<int>& sortedArray
) {
    if (currentDb == nullptr) {
        return false;
    }

    std::string originalText = vectorToString(originalArray);
    std::string sortedText = vectorToString(sortedArray);

    const char* sql =
        "INSERT INTO arrays (user_id, original_array, sorted_array) "
        "VALUES (?, ?, ?);";

    sqlite3_stmt* statement;

    int result = sqlite3_prepare_v2(currentDb, sql, -1, &statement, nullptr);

    if (result != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_int(statement, 1, userId);
    sqlite3_bind_text(statement, 2, originalText.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(statement, 3, sortedText.c_str(), -1, SQLITE_TRANSIENT);

    result = sqlite3_step(statement);

    sqlite3_finalize(statement);

    return result == SQLITE_DONE;
}

std::vector<SavedArray> getSavedArrays(int userId) {
    std::vector<SavedArray> arrays;

    if (currentDb == nullptr) {
        return arrays;
    }

    const char* sql =
        "SELECT id, original_array, sorted_array, created_at "
        "FROM arrays WHERE user_id = ? ORDER BY id DESC;";

    sqlite3_stmt* statement;

    int result = sqlite3_prepare_v2(currentDb, sql, -1, &statement, nullptr);

    if (result != SQLITE_OK) {
        return arrays;
    }

    sqlite3_bind_int(statement, 1, userId);

    while (sqlite3_step(statement) == SQLITE_ROW) {
        SavedArray savedArray;

        savedArray.id = sqlite3_column_int(statement, 0);
        savedArray.originalArray =
            reinterpret_cast<const char*>(sqlite3_column_text(statement, 1));
        savedArray.sortedArray =
            reinterpret_cast<const char*>(sqlite3_column_text(statement, 2));
        savedArray.createdAt =
            reinterpret_cast<const char*>(sqlite3_column_text(statement, 3));

        arrays.push_back(savedArray);
    }

    sqlite3_finalize(statement);

    return arrays;
}

bool clearArrays() {
    return executeSql("DELETE FROM arrays;");
}

std::string vectorToString(const std::vector<int>& array) {
    std::ostringstream oss;

    for (size_t i = 0; i < array.size(); ++i) {
        oss << array[i];

        if (i + 1 < array.size()) {
            oss << ",";
        }
    }

    return oss.str();
}

std::vector<int> stringToVector(const std::string& text) {
    std::vector<int> array;
    std::stringstream ss(text);
    std::string item;

    while (std::getline(ss, item, ',')) {
        if (!item.empty()) {
            array.push_back(std::stoi(item));
        }
    }

    return array;
}