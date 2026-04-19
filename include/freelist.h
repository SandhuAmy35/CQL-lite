#pragma once
#include <vector>
#include <cstdint>

namespace godbms {

class FreeList {
private:
    uint64_t max_page;
    std::vector<uint64_t> free_pages;

public:
    FreeList();
    
    // Returns a free page ID, or allocates a new one if none exist
    uint64_t get_next_page();
    
    // Marks a page as empty/free
    void add_free_page(uint64_t page_id);
    
    // Serializes the freelist to write to disk
    std::vector<uint8_t> serialize() const;
    
    // Loads the freelist from disk
    void deserialize(const std::vector<uint8_t>& data);
};

} // namespace godbms
