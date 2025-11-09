#include <iostream>
#include <unistd.h>
#include <sys/mman.h>
#include <cstring>
#include <fcntl.h>
#include <sys/stat.h>

void memory_mapping() {
    std::cout << "\nMemory Mapping (mmap) Example\n";
    const char* filename = "mmap_test.txt";
    const char* text = "This is a memory-mapped file example.\n";
    size_t text_size = strlen(text);
    
    int fd = open(filename, O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open failed");
        return;
    }
    
    if (ftruncate(fd, text_size) == -1) {
        perror("ftruncate failed");
        close(fd);
        return;
    }
    
    void* addr = mmap(nullptr, text_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (addr == MAP_FAILED) {
        perror("mmap failed");
        close(fd);
        return;
    }
    
    memcpy(addr, text, text_size);
    
    if (msync(addr, text_size, MS_SYNC) == -1) {
        perror("msync failed");
    }
    
    std::cout << "Wrote to memory-mapped file. Contents: " << (char*)addr;
    
    munmap(addr, text_size);
    close(fd);
}

void memory_protection() {
    std::cout << "\nMemory Protection (mprotect) Example\n";
    const size_t page_size = sysconf(_SC_PAGESIZE);
    void* mem = mmap(nullptr, page_size, PROT_READ | PROT_WRITE, 
                     MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (mem == MAP_FAILED) {
        perror("mmap failed");
        return;
    }
    
    int* numbers = static_cast<int*>(mem);
    numbers[0] = 42;
    std::cout << "Wrote value: " << numbers[0] << "\n";
    
    if (mprotect(mem, page_size, PROT_READ) == -1) {
        perror("mprotect failed");
        munmap(mem, page_size);
        return;
    }
    
    std::cout << "Memory is now read-only. Reading value: " << numbers[0] << "\n";

    
    // Clean up
    munmap(mem, page_size);
}

void memory_locking() {
    std::cout << "\nMemory Locking (mlock) Example\n";
    const size_t size = 4096; // One page
    void* mem = malloc(size);
    if (!mem) {
        perror("malloc failed");
        return;
    }
    
    if (mlock(mem, size) == -1) {
        perror("mlock failed (run as root for this to work)");
    } else {
        std::cout << "Successfully locked memory page in RAM\n";
        memset(mem, 0, size);
        
        if (munlock(mem, size) == -1) {
            perror("munlock failed");
        }
    }
    
    free(mem);
}
