#include "../include/btree.h"
#include <map>
#include <iostream>

namespace godbms {

// BNode Implementation (Byte-level abstractions)
uint16_t BNode::btype() const { return 0; } // 0: leaf, 1: internal
uint16_t BNode::nkeys() const { return 0; }
void BNode::set_header(uint16_t btype, uint16_t nkeys) {}
uint64_t BNode::get_ptr(uint16_t idx) const { return 0; }
uint16_t BNode::offset_pos(uint16_t idx) const { return 0; }
uint16_t BNode::kv_pos(uint16_t idx) const { return 0; }
std::vector<uint8_t> BNode::get_key(uint16_t idx) const { return {}; }
std::vector<uint8_t> BNode::get_val(uint16_t idx) const { return {}; }

// Temporary fallback to make the DB usable while you build the byte-level B-Tree
static std::map<std::string, std::string> temp_tree_storage;

// BTree Implementation
void BTree::insert(const std::vector<uint8_t>& key, const std::vector<uint8_t>& val) {
    std::string k(key.begin(), key.end());
    std::string v(val.begin(), val.end());
    temp_tree_storage[k] = v;
}

bool BTree::remove(const std::vector<uint8_t>& key) {
    std::string k(key.begin(), key.end());
    return temp_tree_storage.erase(k) > 0;
}

std::vector<uint8_t> BTree::search(const std::vector<uint8_t>& key) {
    std::string k(key.begin(), key.end());
    if (temp_tree_storage.find(k) != temp_tree_storage.end()) {
        std::string v = temp_tree_storage[k];
        return std::vector<uint8_t>(v.begin(), v.end());
    }
    return {};
}

// Debug helper to print the tree
void print_tree_contents() {
    if (temp_tree_storage.empty()) {
        std::cout << "Empty set.\n";
        return;
    }
    std::cout << "KEY\t|\tVALUE\n---------------------\n";
    for (const auto& pair : temp_tree_storage) {
        std::cout << pair.first << "\t|\t" << pair.second << "\n";
    }
}

} // namespace godbms
