#include <iostream>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <cstring>


void server() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[1024] = {0};
    
    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    
    // Set socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);
    
    // Bind socket to port 8080
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    
    // Listen for connections
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }
    
    std::cout << "Server listening on port 8080..." << std::endl;
    if ((new_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen)) < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }
    
    ssize_t valread = read(new_socket, buffer, 1024);
    std::cout << "Server received: " << buffer << std::endl;
    
    const char* response = "Hello from server!";
    send(new_socket, response, strlen(response), 0);
    
    close(new_socket);
    close(server_fd);
}

void client() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[1024] = {0};
    sleep(1);
    
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        return;
    }
    
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    
    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("invalid address");
        return;
    }
    
 
    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connection failed");
        return;
    }
    
  
    const char* message = "Hello from client!";
    send(sock, message, strlen(message), 0);
    std::cout << "Client sent: " << message << std::endl;
    
    ssize_t valread = read(sock, buffer, 1024);
    std::cout << "Client received: " << buffer << std::endl;
    
    close(sock);
}

void udp() {
    std::cout << "\n=== UDP Socket Example ===\n";
    
    int sockfd;
    struct sockaddr_in servaddr, cliaddr;
    
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket creation failed");
        return;
    }
    
    memset(&servaddr, 0, sizeof(servaddr));
    memset(&cliaddr, 0, sizeof(cliaddr));
    
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(8081);
    
    if (bind(sockfd, (const struct sockaddr*)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        close(sockfd);
        return;
    }
    
    pid_t pid = fork();
    if (pid == 0) {  // Child process - server
        char buffer[1024];
        socklen_t len = sizeof(cliaddr);
        
        std::cout << "UDP Server waiting for data..." << std::endl;
        
        ssize_t n = recvfrom(sockfd, buffer, sizeof(buffer), 0, 
                            (struct sockaddr*)&cliaddr, &len);
        buffer[n] = '\0';
        std::cout << "UDP Server received: " << buffer << std::endl;
        
        const char* response = "UDP Server response";
        sendto(sockfd, response, strlen(response), 0, 
              (const struct sockaddr*)&cliaddr, len);
    } else { 
        sleep(1);
        
        struct sockaddr_in servaddr;
        memset(&servaddr, 0, sizeof(servaddr));
        
        servaddr.sin_family = AF_INET;
        servaddr.sin_port = htons(8081);
        servaddr.sin_addr.s_addr = INADDR_LOOPBACK;
        
        const char* message = "Hello UDP Server!";
        sendto(sockfd, message, strlen(message), 0, 
              (const struct sockaddr*)&servaddr, sizeof(servaddr));
        std::cout << "UDP Client sent: " << message << std::endl;
        
        char buffer[1024];
        socklen_t len = sizeof(servaddr);
        ssize_t n = recvfrom(sockfd, buffer, sizeof(buffer), 0, 
                            (struct sockaddr*)&servaddr, &len);
        buffer[n] = '\0';
        std::cout << "UDP Client received: " << buffer << std::endl;
        
        wait(nullptr);  
    }
    
    close(sockfd);
}

