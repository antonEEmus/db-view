#include <stdio.h>
#include <getopt.h>
#include <unistd.h>

#include "../header/common.h"
#include "../header/db.h"
#include "../header/files.h"

static void printUsage(char *argv[]);

int main(int argc, char** argv) {
    char *filePath = NULL;
    bool isNewFile = false;
    int database_fd = -1;
    db_header_t header = {};

    char c;
    while ((c = getopt(argc, argv, "nf:")) != -1) {
        switch (c) {
            case 'n':
                isNewFile = true;
                break;
            case 'f':
                filePath = optarg;
                break;
            default:
                return -1;
        }
    }

    if (filePath == NULL) {
        printf("File path is a required argument\n");
        printUsage(argv);
        return 0;
    }

    printf("New file: %i, file path: %s\n", isNewFile, filePath);

    if (isNewFile) {
        database_fd = create_db_file(filePath);
        if (database_fd == STATUS_ERROR) {
            printf("Error creating new database file\n");
            return STATUS_ERROR;
        }
        init_db_header(&header);
    } else {
        database_fd = open_db_file(filePath);
        if (database_fd == STATUS_ERROR) {
            printf("Error opening database file\n");
            return STATUS_ERROR;
        }
        if (read_db_header(database_fd, &header) == STATUS_ERROR) {
            printf("Error writing database header\n");
            return STATUS_ERROR;
        }
        if (validate_db_header(&header) == STATUS_ERROR) {
            printf("Error validating database header\n");
            return STATUS_ERROR;
        }
    }

    printf("DB file descriptor: %d\n", database_fd);

    if (write_db_header(database_fd, &header) == STATUS_ERROR) {
        printf("Error writing database header\n");
        return STATUS_ERROR;
    }
    lseek(database_fd, SEEK_SET, 0);
    if (read_db_header(database_fd, &header) == STATUS_ERROR) {
        printf("Error writing database header\n");
        return STATUS_ERROR;
    }

    printf("DB Header:\n");
    printf("Magic value: %d, version: %d, count: %d, file size: %d\n",
        header.magic_value, header.version, header.count, header.file_size);
    return 0;
}

inline void printUsage(char *argv[]) {
    printf("Usage: %s -n -f <database file>\n", argv[0]);
    printf("\t -n - create new database file\n");
    printf("\t -f - (required) path to database file\n");
}
