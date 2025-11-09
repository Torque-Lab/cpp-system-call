#include <iostream>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <cstring>
#include <fcntl.h>
#include <sys/stat.h>


void test_message_queue() {
   
    key_t key = ftok("msgqfile", 65);
    int msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget failed");
        return;
    }
    
  
    struct msg_buffer {
        long msg_type;
        char msg_text[100];
    } message;
    
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork failed");
        return;
    }
    
    if (pid == 0) { 
        msgrcv(msgid, &message, sizeof(message.msg_text), 1, 0);
        std::cout << "Child received: " << message.msg_text << "\n";
        
        // Clean up
        msgctl(msgid, IPC_RMID, NULL);
    } else { 
        message.msg_type = 1;
        strcpy(message.msg_text, "Hello from parent!");
        msgsnd(msgid, &message, sizeof(message.msg_text), 0);
        wait(nullptr);  
    }
}

void test_shared_memory() {
    std::cout << "\n=== Shared Memory Example ===\n";
    
    // Create shared memory segment
    int shmid = shmget(IPC_PRIVATE, 1024, 0666 | IPC_CREAT);
    if (shmid == -1) {
        perror("shmget failed");
        return;
    }
    
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork failed");
        return;
    }
    
    if (pid == 0) { 
        char* str = (char*)shmat(shmid, nullptr, 0);
        std::cout << "Child read from shared memory: " << str << "\n";
        shmdt(str);
    } else { 
        char* str = (char*)shmat(shmid, nullptr, 0);
        strcpy(str, "Hello from shared memory!");
        std::cout << "Parent wrote to shared memory\n";
        shmdt(str);
        
        wait(nullptr); 
        
        // Clean up
        shmctl(shmid, IPC_RMID, NULL);
    }
}

void test_semaphores() {
    key_t key = ftok("semfile", 65);
    int semid = semget(key, 1, 0666 | IPC_CREAT);
    if (semid == -1) {
        perror("semget failed");
        return;
    }
    
    union semun {
        int val;
        struct semid_ds *buf;
        unsigned short *array;
    } sem_union;
    
    sem_union.val = 1;
    if (semctl(semid, 0, SETVAL, sem_union) == -1) {
        perror("semctl(..., SETVAL) failed");
        return;
    }
    
    struct sembuf sb = {0, -1, 0};  
    
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork failed");
        return;
    }
    
    if (pid == 0) { 
        std::cout << "Child trying to acquire semaphore...\n";
        semop(semid, &sb, 1);
        std::cout << "Child acquired semaphore\n";
        sleep(2); 
        
        sb.sem_op = 1;
        semop(semid, &sb, 1);
        std::cout << "Child released semaphore\n";
    } else { 
        std::cout << "Parent trying to acquire semaphore...\n";
        semop(semid, &sb, 1);
        std::cout << "Parent acquired semaphore\n";
        
        sb.sem_op = 1;
        semop(semid, &sb, 1);
        std::cout << "Parent released semaphore\n";
        
        wait(nullptr); 
        
        // Clean up
        semctl(semid, 0, IPC_RMID, 0);
    }
}
