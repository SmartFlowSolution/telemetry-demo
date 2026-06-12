#pragma once

#include "../metrics/Metric.hpp"

#include <sqlite3.h>

#include <string>
#include <vector>

class SQLiteStore {
public:
    explicit SQLiteStore(std::string path);
    ~SQLiteStore();

    SQLiteStore(const SQLiteStore &) = delete;
    SQLiteStore &operator=(const SQLiteStore &) = delete;

    void open();
    void migrate();
    void insert(const std::string &device_id, const std::vector<Metric> &metrics);

private:
    void exec(const char *sql);

    std::string path_;
    sqlite3 *db_{nullptr};
};
