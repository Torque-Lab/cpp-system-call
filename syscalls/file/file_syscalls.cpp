#include <iostream>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/uio.h>
#include <cstring>

void basic_file_ops() {
    std::cout << "\nBasic File Operations\n";
    const char* filename = "test_file.txt";
    
    // Open or create file (read-write, create if not exists, truncate)
    int fd = open(filename, O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open failed");
        return;
    }
    const char* data = "Hello, Linux File System Calls!\n";
    ssize_t bytes_written = write(fd, data, strlen(data));
    if (bytes_written == -1) {
        perror("write failed");
        close(fd);
        return;
    }
    std::cout << "Wrote " << bytes_written << " bytes to file\n";
    
    // Seek to beginning
    off_t offset = lseek(fd, 0, SEEK_SET);
    if (offset == -1) {
        perror("lseek failed");
        close(fd);
        return;
    }
    
    char buffer[256] = {0};
    ssize_t bytes_read = read(fd, buffer, sizeof(buffer) - 1);
    if (bytes_read == -1) {
        perror("read failed");
    } else {
        std::cout << "Read " << bytes_read << " bytes: " << buffer;
    }
    
   
    struct stat file_stat;
    if (fstat(fd, &file_stat) == 0) {
        std::cout << "\nFile status:\n";
        std::cout << "Size: " << file_stat.st_size << " bytes\n";
        std::cout << " Inode: " << file_stat.st_ino << "\n";
        std::cout << " Permissions: " << std::oct << (file_stat.st_mode & 0777) << std::dec << "\n";
    }
    
    close(fd);
}

void io_vectors() {
    std::cout << "\nScatter/Gather I/O (readv/writev)\n";
    const char* filename = "vector_io.txt";
    int fd = open(filename, O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open failed");
        return;
    }
    
    // Prepare data to write
    const char* str1 = "First part\n";
    const char* str2 = "Second part\n";
    const char* str3 = "Third part\n";
    
    struct iovec iov[3];
    iov[0].iov_base = (void*)str1;
    iov[0].iov_len = strlen(str1);
    iov[1].iov_base = (void*)str2;
    iov[1].iov_len = strlen(str2);
    iov[2].iov_base = (void*)str3;
    iov[2].iov_len = strlen(str3);
    
    // Write all three strings with one system call
    ssize_t written = writev(fd, iov, 3);
    if (written == -1) {
        perror("writev failed");
    } else {
        std::cout << "Wrote " << written << " bytes using writev\n";
    }
    
    lseek(fd, 0, SEEK_SET);
    
    char buf1[20], buf2[20], buf3[20];
    iov[0].iov_base = buf1;
    iov[0].iov_len = sizeof(buf1);
    iov[1].iov_base = buf2;
    iov[1].iov_len = sizeof(buf2);
    iov[2].iov_base = buf3;
    iov[2].iov_len = sizeof(buf3);
    
    ssize_t read_count = readv(fd, iov, 3);
    if (read_count == -1) {
        perror("readv failed");
    } else {
        std::cout << "Read " << read_count << " bytes using readv\n";
        std::cout << "Data read:\n" << buf1 << buf2 << buf3;
    }
    
    close(fd);
}

void file_metadata() {
    std::cout << "\nFile Metadata (stat, chmod, chown)\n";
    const char* filename = "metadata_test.txt";
    
    int fd = open(filename, O_CREAT | O_WRONLY, 0644);
    if (fd == -1) {
        perror("create file failed");
        return;
    }
    close(fd);
    
    if (chmod(filename, 0755) == -1) {
        perror("chmod failed");
    } else {
        std::cout << "Changed file permissions to 0755\n";
    }
    
    struct stat st;
    if (stat(filename, &st) == 0) {
        std::cout << "File info for " << filename << ":\n";
        std::cout << "Size: " << st.st_size << " bytes\n";
        std::cout << "Owner UID: " << st.st_uid << "\n";
        std::cout << "Group GID: " << st.st_gid << "\n";
        std::cout << " Permissions: " << std::oct << (st.st_mode & 0777) << std::dec << "\n";
    }
    
}
