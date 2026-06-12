#include "metrics/Metric.hpp"
#include "storage/SQLiteStore.hpp"

#include <cassert>
#include <cstdio>
#include <sqlite3.h>
#include <vector>

int main()
{
    const char *path = "/tmp/telemetry-demo-storage-test.db";
    std::remove(path);

    SQLiteStore store(path);
    store.open();
    store.migrate();
    store.insert("device-1", {{"temperature", 21.5, "C", "test", "2026-01-01T00:00:00Z"}});

    sqlite3 *db = nullptr;
    assert(sqlite3_open(path, &db) == SQLITE_OK);

    sqlite3_stmt *stmt = nullptr;
    assert(sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM metrics;", -1, &stmt, nullptr) == SQLITE_OK);
    assert(sqlite3_step(stmt) == SQLITE_ROW);
    assert(sqlite3_column_int(stmt, 0) == 1);

    sqlite3_finalize(stmt);
    sqlite3_close(db);
}
