#include <stdio.h>
#include <getopt.h>
#include <stdlib.h>
#include <unistd.h>

#include "../header/common.h"
#include "../header/db.h"
#include "../header/files.h"
// #include "db.c"
// #include "files.c"

static void print_usage(char *argv[]);

int main(int argc, char** argv) {
    char *file_path= NULL;
    char *add_str = NULL;
    bool isNewFile = false;
    int database_fd = -1;
    db_header_t header = {};
    employee_t *employees = NULL;

    char c;
    while ((c = getopt(argc, argv, "nf:a:")) != -1) {
        switch (c) {
            case 'n':
                isNewFile = true;
                break;
            case 'f':
                file_path = optarg;
                break;
            case 'a':
                add_str = optarg;
                break;
            default:
                return -1;
        }
    }

    if (file_path == NULL) {
        printf("File path is a required argument\n");
        print_usage(argv);
        return 0;
    }

    if (isNewFile) {
        database_fd = create_db_file(file_path);
        if (database_fd == STATUS_ERROR) {
            printf("Error creating new database file.\n");
            return STATUS_ERROR;
        }
        init_db_header(&header);
    } else {
        database_fd = open_db_file(file_path);
        if (database_fd == STATUS_ERROR) {
            printf("Error opening database file\n");
            return STATUS_ERROR;
        }
        if (read_db_header(database_fd, &header) != STATUS_SUCCESS) {
            printf("Error reading database header\n");
            return STATUS_ERROR;
        }
        if (validate_db_header(&header) != STATUS_SUCCESS) {
            printf("Error validating database header\n");
            return STATUS_ERROR;
        }
    }

    if (add_str != NULL) {
        if (add_employee(database_fd, &header, &employees, add_str) != STATUS_SUCCESS) {
            printf("Error adding new employee");
            return STATUS_ERROR;
        }
    }

    if (write_db(database_fd, &header, employees) != STATUS_SUCCESS) {
        printf("Error writing employee data\n");
        return STATUS_ERROR;
    }
    if (lseek(database_fd, SEEK_SET, 0) != 0) {
        perror("lseek");
        return STATUS_ERROR;
    }
    if (read_db_header(database_fd, &header) != STATUS_SUCCESS) {
        printf("Error reading database header\n");
        return STATUS_ERROR;
    }

    printf("Total employee count: %d, file size: %u\n", header.count, header.file_size);
    return STATUS_SUCCESS;
}

inline void print_usage(char *argv[]) {
    printf("Usage: %s -n -f <database file>\n", argv[0]);
    printf("\t -n - create new database file\n");
    printf("\t -f - (required) path to database file\n");
}
