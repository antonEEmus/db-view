#include <stdio.h>
#include <getopt.h>

#include "../header/common.h"
#include "../header/files.h"

void printUsage(char *argv[]);

int main(int argc, char** argv) {
    char *filePath = NULL;
    bool isNewFile = false;
    int database_fd = -1;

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
            printf("Cannot create new database file\n");
            return STATUS_ERROR;
        }
    } else {
        database_fd = open_db_file(filePath);
        if (database_fd == STATUS_ERROR) {
            printf("Cannot open database file\n");
            return STATUS_ERROR;
        }
    }
    printf("DB file descriptor: %d\n", database_fd);
    return 0;
}

void printUsage(char *argv[]) {
    printf("Usage: %s -n -f <database file>\n", argv[0]);
    printf("\t -n - create new database file\n");
    printf("\t -f - (required) path to database file\n");
}
