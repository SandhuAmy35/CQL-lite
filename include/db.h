#pragma once
#include "btree.h"
#include <string>
#include <vector>
#include <map>

namespace godbms {

struct Column {
    std::string name;
    std::string type; // "int", "bytes"
};

struct TableDef {
    std::string name;
    std::vector<Column> columns;
    std::vector<std::string> indexes;
    std::string primary_key;
};

class Database {
private:
    BTree tree;
    std::map<std::string, TableDef> tables;

public:
    Database(const std::string& filepath);
    
    // DDL
    void create_table(const TableDef& def);
    
    // DML
    void insert_row(const std::string& table_name, const std::vector<std::vector<uint8_t>>& values);
    void delete_row(const std::string& table_name, const std::vector<uint8_t>& primary_key);
    
    // Query Parsing
    void execute_query(const std::string& query);
};

} // namespace godbms
