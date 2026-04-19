#include "../include/freelist.h"

namespace godbms {

FreeList::FreeList() : max_page(0) {}

uint64_t FreeList::get_next_page() {
    if (!free_pages.empty()) {
        uint64_t page = free_pages.back();
        free_pages.pop_back();
        return page;
    }
    // Allocate a new page if no free ones exist
    max_page++;
    return max_page;
}

void FreeList::add_free_page(uint64_t page_id) {
    free_pages.push_back(page_id);
}

std::vector<uint8_t> FreeList::serialize() const {
    // In a full implementation, you would convert the max_page 
    // and vector of free_pages into a raw byte array here.
    return std::vector<uint8_t>();
}

void FreeList::deserialize(const std::vector<uint8_t>& data) {
    // Reverse the serialize process here
}

} // namespace godbms
