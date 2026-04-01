#pragma once

#include <string>
#include <sqlite3.h>

class DBBuffer
{
public:
    DBBuffer(const std::string& db_path);
    ~DBBuffer();

    bool init();

    void store_message(const std::string& msg);
    bool get_next_message(int& id, std::string& msg);
    void delete_message(int id);
    int count_messages();

private:
    sqlite3* db;
};