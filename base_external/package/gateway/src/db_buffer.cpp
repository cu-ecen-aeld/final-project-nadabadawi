#include "db_buffer.h"
#include <iostream>

DBBuffer::DBBuffer(const std::string& db_path)
{
    if (sqlite3_open(db_path.c_str(), &db)) {
        std::cerr << "Can't open database\n";
        db = nullptr;
    }
}

DBBuffer::~DBBuffer()
{
    if (db)
        sqlite3_close(db);
}

bool DBBuffer::init()
{
    const char* sql =
        "CREATE TABLE IF NOT EXISTS message_buffer ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "payload TEXT);";

    char* err;

    if (sqlite3_exec(db, sql, 0, 0, &err) != SQLITE_OK) {
        std::cerr << "SQL error: " << err << "\n";
        sqlite3_free(err);
        return false;
    }

    return true;
}

int DBBuffer::count_messages() {
    sqlite3_stmt* stmt;
    int count = 0;

    const char* query = "SELECT COUNT(*) FROM message_buffer;";

    if (sqlite3_prepare_v2(db, query, -1, &stmt, NULL) == SQLITE_OK) {
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            count = sqlite3_column_int(stmt, 0);
        }
    }

    sqlite3_finalize(stmt);
    return count;
}

void DBBuffer::store_message(const std::string& msg)
{
    std::string sql =
        "INSERT INTO message_buffer(payload) VALUES('" + msg + "');";

    sqlite3_exec(db, sql.c_str(), 0, 0, 0);
}

bool DBBuffer::get_next_message(int& id, std::string& msg)
{
    sqlite3_stmt* stmt;

    const char* sql =
        "SELECT id, payload FROM message_buffer ORDER BY id LIMIT 1;";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
        return false;

    int rc = sqlite3_step(stmt);

    if (rc == SQLITE_ROW)
    {
        id = sqlite3_column_int(stmt, 0);
        msg = (const char*)sqlite3_column_text(stmt, 1);

        sqlite3_finalize(stmt);
        return true;
    }

    sqlite3_finalize(stmt);
    return false;
}

void DBBuffer::delete_message(int id)
{
    std::string sql =
        "DELETE FROM message_buffer WHERE id=" + std::to_string(id);

    sqlite3_exec(db, sql.c_str(), 0, 0, 0);
}