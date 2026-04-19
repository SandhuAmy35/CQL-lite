#include "../include/db.h"
#include <iostream>
#include <sstream>
#include <algorithm>

namespace godbms {

// Forward declare the debug helper from btree.cpp
void print_tree_contents();

Database::Database(const std::string& filepath) {
    // In a full implementation, you would initialize MmapManager here
    // and load the root_page of the BTree.
}

void Database::create_table(const TableDef& def) {
    tables[def.name] = def;
    std::cout << "Table '" << def.name << "' created.\n";
}

void Database::insert_row(const std::string& table_name, const std::vector<std::vector<uint8_t>>& values) {
    if (values.size() < 2) return;
    // For simplicity, assume index 0 is primary key, index 1 is data
    tree.insert(values[0], values[1]);
    std::cout << "1 row inserted.\n";
}

void Database::delete_row(const std::string& table_name, const std::vector<uint8_t>& primary_key) {
    if (tree.remove(primary_key)) {
        std::cout << "1 row deleted.\n";
    } else {
        std::cout << "Record not found.\n";
    }
}

void Database::execute_query(const std::string& query) {
    std::istringstream iss(query);
    std::string cmd;
    iss >> cmd;
    
    // Convert to uppercase
    std::transform(cmd.begin(), cmd.end(), cmd.begin(), ::toupper);

    if (cmd == "INSERT") {
        std::string id, data;
        iss >> id >> data;
        if (!id.empty() && !data.empty()) {
            std::vector<uint8_t> key(id.begin(), id.end());
            std::vector<uint8_t> val(data.begin(), data.end());
            insert_row("default", {key, val});
        } else {
            std::cout << "Syntax: insert <id> <data>\n";
        }
    } 
    else if (cmd == "SELECT") {
        print_tree_contents();
    } 
    else if (cmd == "DELETE") {
        std::string id;
        iss >> id;
        if (!id.empty()) {
            std::vector<uint8_t> key(id.begin(), id.end());
            delete_row("default", key);
        } else {
            std::cout << "Syntax: delete <id>\n";
        }
    } 
    else {
        std::cout << "Unknown command. Try INSERT, SELECT, or DELETE.\n";
    }
}

} // namespace godbms
