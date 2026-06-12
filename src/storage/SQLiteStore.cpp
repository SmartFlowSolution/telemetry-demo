#include "SQLiteStore.hpp"

#include <stdexcept>
#include <utility>

SQLiteStore::SQLiteStore(std::string path) : path_(std::move(path)) {}

SQLiteStore::~SQLiteStore()
{
    if (db_ != nullptr) {
        sqlite3_close(db_);
    }
}

void SQLiteStore::open()
{
    if (sqlite3_open(path_.c_str(), &db_) != SQLITE_OK) {
        throw std::runtime_error("cannot open sqlite database: " + path_);
    }
}

void SQLiteStore::exec(const char *sql)
{
    char *error = nullptr;
    if (sqlite3_exec(db_, sql, nullptr, nullptr, &error) != SQLITE_OK) {
        std::string message = error ? error : "unknown sqlite error";
        sqlite3_free(error);
        throw std::runtime_error(message);
    }
}

void SQLiteStore::migrate()
{
    exec("CREATE TABLE IF NOT EXISTS metrics ("
         "id INTEGER PRIMARY KEY AUTOINCREMENT,"
         "device_id TEXT NOT NULL,"
         "timestamp TEXT NOT NULL,"
         "source TEXT NOT NULL,"
         "name TEXT NOT NULL,"
         "value REAL NOT NULL,"
         "unit TEXT NOT NULL);");

    char *error = nullptr;
    if (sqlite3_exec(db_, "ALTER TABLE metrics ADD COLUMN source TEXT NOT NULL DEFAULT 'unknown';", nullptr,
                     nullptr, &error) != SQLITE_OK) {
        sqlite3_free(error);
    }
}

void SQLiteStore::insert(const std::string &device_id, const std::vector<Metric> &metrics)
{
    sqlite3_stmt *stmt = nullptr;
    const char *sql =
        "INSERT INTO metrics(device_id, timestamp, source, name, value, unit) VALUES (?, ?, ?, ?, ?, ?);";

    if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error("cannot prepare insert statement");
    }

    for (const auto &metric : metrics) {
        sqlite3_bind_text(stmt, 1, device_id.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, metric.timestamp.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 3, metric.source.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 4, metric.name.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_double(stmt, 5, metric.value);
        sqlite3_bind_text(stmt, 6, metric.unit.c_str(), -1, SQLITE_TRANSIENT);

        if (sqlite3_step(stmt) != SQLITE_DONE) {
            sqlite3_finalize(stmt);
            throw std::runtime_error("cannot insert metric");
        }

        sqlite3_reset(stmt);
        sqlite3_clear_bindings(stmt);
    }

    sqlite3_finalize(stmt);
}
