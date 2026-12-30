#include "common.h"
#include <getopt.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

typedef struct args_t {
    char *file_path;
    char *add_str;
    char *update_str;
    char *name_str;
    bool is_new_file;
    bool should_list;
    bool should_read;
    bool should_write;
    bool should_remove;
} args_t;

static const struct option arg_options[] = {
    { .name = "new-file",  .has_arg = no_argument,       .flag = 0, .val = 'n' },
    { .name = "file-path", .has_arg = required_argument, .flag = 0, .val = 'f' },
    { .name = "add",       .has_arg = required_argument, .flag = 0, .val = 'a' },
    { .name = "update",    .has_arg = required_argument, .flag = 0, .val = 'u' },
    { .name = "list",      .has_arg = no_argument,       .flag = 0, .val = 'l' },
    { .name = "remove",    .has_arg = no_argument,       .flag = 0, .val = 'r' },
    { .name = "name",      .has_arg = required_argument, .flag = 0, .val = 0 },
    { .name = 0,           .has_arg = 0,                 .flag = 0, .val = 0 },
};

static const char *options_str = "nlf:a:u:l";

static void print_usage(char *argv[]);

status_t parse_args(int argc, char **argv, args_t *args) {
    args->is_new_file = false;
    args->should_list = false;
    args->should_read = false;
    args->should_write = false;

    int val;
    int option_index = 0;
    struct option opt;
    while ((val = getopt_long_only(
            argc,
            argv,
            options_str,
            arg_options,
            &option_index)) != -1) {
        switch (val) {
            case 'n':
                args->is_new_file = true;
                args->should_write = true;
                break;
            case 'f':
                args->file_path = optarg;
                break;
            case 'a':
                args->add_str = optarg;
                args->should_write = true;
                break;
            case 'u':
                args->update_str = optarg;
                args->should_write = true;
                break;
            case 'l':
                args->should_list = true;
                args->should_read = true;
                break;
            case 'r':
                args->should_remove = true;
                args->should_write = true;
                break;
            case 0:
                opt = arg_options[option_index];
                if (strcmp("name", opt.name) == 0) args->name_str = optarg;
                break;
            case '?':
                printf("Unexpected input.\n");
                print_usage(argv);
                return STATUS_ERROR;
            default:
                return STATUS_ERROR;
        }
    }

    if (args->file_path == NULL) {
        printf("File path is a required argument\n");
        print_usage(argv);
        return STATUS_ERROR;
    }

    return STATUS_SUCCESS;
}

inline void print_usage(char *argv[]) {
    printf("Usage: %s -n -f <database file>\n", argv[0]);
    printf("\t -n - create new database file\n");
    printf("\t -f - (required) path to database file\n");
    printf("\t -a - add a new employee, input name, address and salary in CSV format (\"Bob Smith,Wall st.,1499.99\")\n");
    printf("\t -l - list all employees in the database\n");
}
