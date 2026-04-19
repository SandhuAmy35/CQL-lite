#include "../include/mmap.h"
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <iostream>

namespace godbms {

MmapResult MmapManager::mmap_file(const std::string& filename, size_t file_size) {
    MmapResult result = {nullptr, 0, -1};

    // Open file (create if it doesn't exist)
    int fd = open(filename.c_str(), O_RDWR | O_CREAT, S_IRUSR | S_IWUSR);
    if (fd == -1) {
        std::cerr << "Failed to open file for mmap." << std::endl;
        return result;
    }

    // Ensure the file is large enough
    struct stat st;
    fstat(fd, &st);
    if (st.st_size < file_size) {
        if (ftruncate(fd, file_size) != 0) {
            std::cerr << "Failed to truncate file." << std::endl;
            close(fd);
            return result;
        }
    }

    // Map memory
    void* data = mmap(nullptr, file_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (data == MAP_FAILED) {
        std::cerr << "mmap failed." << std::endl;
        close(fd);
        return result;
    }

    result.data = static_cast<uint8_t*>(data);
    result.size = file_size;
    result.fd = fd;
    return result;
}

void MmapManager::munmap_file(MmapResult& mmap_data) {
    if (mmap_data.data != nullptr) {
        munmap(mmap_data.data, mmap_data.size);
    }
    if (mmap_data.fd != -1) {
        close(mmap_data.fd);
    }
}

} // namespace godbms
