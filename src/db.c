#include "../header/db.h"

#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>

#include "../header/common.h"

void init_db_header(db_header_t *header) {
    if (header == NULL) {
        return;
    }
    header->magic_value = HEADER_MAGIC_VALUE;
    header->version = 1;
    header->count = 0;
    header->file_size = sizeof(db_header_t);
}

int validate_db_header(const db_header_t *header) {
    if (header == NULL) {
        printf("Invalid header pointer\n");
        return STATUS_ERROR;
    }
    if (header->magic_value != HEADER_MAGIC_VALUE) {
        printf("Invalid db header magic value: %d\n", header->magic_value);
        return STATUS_ERROR;
    }
    if (header->version != 1) {
        printf("Invalid db version: %d\n", header->version);
        return STATUS_ERROR;
    }
    if (header->file_size != sizeof(db_header_t)) {
        printf("Invalid db file size: %d\n", header->file_size);
        return STATUS_ERROR;
    }
    return STATUS_SUCCESS;
}

int read_db_header(int db_fd, db_header_t *header) {
    if (db_fd < 0) {
        printf("Invalid db file descriptor: %d\n", db_fd);
        return STATUS_ERROR;
    }
    if (header == NULL) {
        printf("Invalid header pointer\n");
        return STATUS_ERROR;
    }
    if (read(db_fd, header, sizeof(db_header_t)) != sizeof(db_header_t)) {
        perror("read");
        return STATUS_ERROR;
    }

    header->magic_value = ntohs(header->magic_value);
    header->version = ntohs(header->version);
    header->count = ntohs(header->count);
    header->file_size= ntohl(header->file_size);
    return STATUS_SUCCESS;
}

int write_db_header(int db_fd, db_header_t *header) {
    if (db_fd < 0) {
        printf("Invalid db file descriptor: %d\n", db_fd);
        return STATUS_ERROR;
    }
    if (header == NULL) {
        printf("Invalid header pointer\n");
        return STATUS_ERROR;
    }

    header->magic_value = htons(header->magic_value);
    header->version = htons(header->version);
    header->count = htons(header->count);
    header->file_size= htonl(header->file_size);

    if (lseek(db_fd, SEEK_SET, 0) != 0) {
        perror("lseek");
        return STATUS_ERROR;
    }
    if (write(db_fd, header, sizeof(db_header_t)) != sizeof(db_header_t)) {
        perror("write");
        return STATUS_ERROR;
    }

    return STATUS_SUCCESS;
}
