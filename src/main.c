#include <stdio.h>
#include <getopt.h>
#include <stdbool.h>

void printUsage(char *argv[]);

int main(int argc, char** argv) {
    char *filePath = NULL;
    bool isNewFile = false;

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

    return 0;
}

void printUsage(char *argv[]) {
    printf("Usage: %s -n -f <database file>\n", argv[0]);
    printf("\t -n - create new database file\n");
    printf("\t -f - (required) path to database file\n");
}
