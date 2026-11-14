#include "../header/files.h"
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

#include "../header/common.h"

int create_db_file(const char *filePath) {
    int fd = open(filePath, O_RDONLY);
    if (fd != -1) {
        close(fd);
        printf("File already exists\n");
        return STATUS_ERROR;
    }
    fd = open(filePath, O_RDWR | O_CREAT, 0644);
    if (fd == -1) {
        perror("open");
        return STATUS_ERROR;
    }
    return fd;
}

int open_db_file(const char *filePath) {
    const int fd = open(filePath, O_RDWR, 0644);
    if (fd == -1) {
        perror("open");
        return STATUS_ERROR;
    }
    return fd;
}
