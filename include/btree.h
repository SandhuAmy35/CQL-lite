#include "../include/btree.h"
#include <cstring>
#include <iostream>
#include <cassert>

namespace godbms {

// ==========================================================
// 1. BINARY NODE FORMATTING (The lowest level of the DB)
// ==========================================================
// Node Layout:
// | btype (2 bytes) | nkeys (2 bytes) | pointers/offsets | key-values |
//
// btype: 1 for internal node, 2 for leaf node

// Helper: Read a 16-bit integer from raw bytes (Little Endian)
uint16_t read_uint16(const std::vector<uint8_t>& data, uint16_t offset) {
    return data[offset] | (data[offset + 1] << 8);
}

// Helper: Write a 16-bit integer to raw bytes
void write_uint16(std::vector<uint8_t>& data, uint16_t offset, uint16_t val) {
    data[offset] = val & 0xFF;
    data[offset + 1] = (val >> 8) & 0xFF;
}

// Helper: Read a 64-bit integer (for pointers to other pages)
uint64_t read_uint64(const std::vector<uint8_t>& data, uint16_t offset) {
    uint64_t val = 0;
    for (int i = 0; i < 8; ++i) {
        val |= (static_cast<uint64_t>(data[offset + i]) << (8 * i));
    }
    return val;
}

// Read the node type (Leaf vs Internal)
uint16_t BNode::btype() const { 
    return read_uint16(data, 0); 
}

// Read how many keys are in this node
uint16_t BNode::nkeys() const { 
    return read_uint16(data, 2); 
}

// Write the 4-byte header
void BNode::set_header(uint16_t btype, uint16_t nkeys) {
    write_uint16(data, 0, btype);
    write_uint16(data, 2, nkeys);
}

// Get the pointer to a child node (Only used in Internal Nodes)
// Pointers are 8 bytes each, stored right after the header
uint64_t BNode::get_ptr(uint16_t idx) const {
    assert(idx < nkeys());
    uint16_t pos = HEADER_SIZE + (8 * idx);
    return read_uint64(data, pos);
}

// ==========================================================
// 2. THE BTREE ENGINE (Placeholder for Split/Merge Logic)
// ==========================================================

// For now, to keep your CLI working while you build the complex
// binary tree traversal, we still use a temporary map here.
static std::map<std::string, std::string> temp_tree_storage;

void BTree::insert(const std::vector<uint8_t>& key, const std::vector<uint8_t>& val) {
    // Phase 2 Goal: Replace this with logic that creates a 4096-byte BNode,
    // formats it using the methods above, and splits it if it exceeds 4096 bytes.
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
