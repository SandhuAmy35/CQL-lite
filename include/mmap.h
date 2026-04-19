#pragma once
#include <cstdint>
#include <cstddef>
#include <string>

namespace godbms {

struct MmapResult {
    uint8_t* data;
    size_t size;
    int fd;
};

class MmapManager {
public:
    // Opens a file and maps it into RAM
    static MmapResult mmap_file(const std::string& filename, size_t file_size);
    
    // Unmaps the memory and closes the file
    static void munmap_file(MmapResult& mmap_data);
};

} // namespace godbms
