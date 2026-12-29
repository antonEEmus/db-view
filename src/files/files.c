#include "../inc.h"
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

int create_db_file(const char *file_path) {
    int fd = open(file_path, O_RDONLY);
    if (fd != -1) {
        close(fd);
        printf("File already exists\n");
        return STATUS_ERROR;
    }
    fd = open(file_path, O_RDWR | O_CREAT, 0644);
    if (fd == -1) {
        perror("open");
        return STATUS_ERROR;
    }
    return fd;
}

int open_db_file(const char *file_path) {
    const int fd = open(file_path, O_RDWR, 0644);
    if (fd == -1) {
        perror("open");
        return STATUS_ERROR;
    }
    return fd;
}
