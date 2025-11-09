#include <iostream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <cstring>

void test_fork() {
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork failed");
        return;
    } else if (pid == 0) {
        std::cout << "Child process (PID: " << getpid() << ") - Parent PID: " << getppid() << "\n";
        _exit(42);  
    } else {
        std::cout << "Parent process (PID: " << getpid() << ") - Created child: " << pid << "\n";
        
        int status;
        waitpid(pid, &status, 0);
        
        if (WIFEXITED(status)) {
            std::cout << "Child exited with status: " << WEXITSTATUS(status) << "\n";
        }
    }
}

void test_exec() {
    pid_t pid = fork();
    if (pid == 0) {
        std::cout << "Child process about to execute 'ls -l'\n";
      
        execlp("ls", "ls", "-l", nullptr);
        
        perror("exec failed");
        _exit(1);
    } else if (pid > 0) {
        waitpid(pid, nullptr, 0);
    }
}
