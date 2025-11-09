
#include <iostream>
#include <unistd.h>
#include "syscalls/file/file_syscalls.cpp"
#include "syscalls/memory/memory_syscalls.cpp"
#include "syscalls/network/network_syscalls.cpp"
#include "syscalls/process/process_syscalls.cpp"
#include "syscalls/ipc/ipc_syscalls.cpp"
#include <thread>
int main() {
    std::cout << "File-related System Calls\n";
    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) != nullptr) {
        std::cout << "Current working directory: " << cwd << "\n";
    }
    
    basic_file_ops();
    io_vectors();
    file_metadata();
     std::cout << "Memory Management System Calls\n";
    std::cout << "Page size: " << sysconf(_SC_PAGESIZE) << " bytes\n";
    std::cout << "Total RAM: " << sysconf(_SC_PHYS_PAGES) * sysconf(_SC_PAGESIZE) / (1024*1024) << " MB\n";
    std::cout << "Available RAM: " << sysconf(_SC_AVPHYS_PAGES) * sysconf(_SC_PAGE_SIZE) / (1024*1024) << " MB\n";
    
    memory_mapping();
    memory_protection();
    memory_locking();


    // std::cout << "Network System Calls\n";
    // std::thread server_thread(server);
    // std::thread client_thread(client);
    
    // server_thread.join();
    // client_thread.join();
    
    // udp();
    
    std::cout << "Process-related System Calls\n";
    std::cout << "Process ID: " << getpid() << "\n";
    std::cout << "Parent Process ID: " << getppid() << "\n";
    std::cout << "Real User ID: " << getuid() << "\n";
    std::cout << "Effective User ID: " << geteuid() << "\n";
    std::cout << "Real Group ID: " << getgid() << "\n";
    std::cout << "Effective Group ID: " << getegid() << "\n";
    
    test_fork();
    test_exec();
    std::cout << "=== Inter-Process Communication (IPC) System Calls ===\n";
    
    test_message_queue();
    test_shared_memory();
    test_semaphores();
   
    return 0;
}
