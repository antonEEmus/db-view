#include <stdio.h>
#include <unistd.h>

#define IMPLEMENTATION
#include "inc.h"

int main(int argc, char** argv) {
    int database_fd = -1;

    args_t args;
    db_header_t header;
    employee_t *employees = NULL;

    if (parse_args(argc, argv, &args) != STATUS_SUCCESS) return STATUS_ERROR;

    if (args.is_new_file) {
        database_fd = create_db_file(args.file_path);
        if (database_fd == STATUS_ERROR) {
            printf("Error creating new database file.\n");
            return STATUS_ERROR;
        }
        init_db_header(&header);
    } else {
        database_fd = open_db_file(args.file_path);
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
        if (header.count > 0) {
            if (read_employees(database_fd, &header, &employees) != STATUS_SUCCESS) {
                printf("Error reading employees\n");
                return STATUS_ERROR;
            }
        }
    }

    if (args.add_str != NULL) {
        if (add_employee(database_fd, &header, &employees, args.add_str) != STATUS_SUCCESS) {
            printf("Error adding new employee");
            return STATUS_ERROR;
        }
    }

    if (args.update_str != NULL) {
        if (args.name_str == NULL) {
            printf("Provide a name to edit the employee by.\n");
            return STATUS_ERROR;
        }
        if (update_employee(database_fd, &header, &employees, args.name_str, args.update_str) != STATUS_SUCCESS) {
            printf("Error adding new employee");
            return STATUS_ERROR;
        }
    }

    if (args.should_write) {
        if (write_db(database_fd, &header, employees) != STATUS_SUCCESS) {
            printf("Error writing employee data\n");
            return STATUS_ERROR;
        }
    }

    if (args.should_read) {
        if (lseek(database_fd, SEEK_SET, 0) == -1) {
            perror("lseek");
            return STATUS_ERROR;
        }
        if (read_db_header(database_fd, &header) != STATUS_SUCCESS) {
            printf("Error reading database header\n");
            return STATUS_ERROR;
        }
        if (read_employees(database_fd, &header, &employees) != STATUS_SUCCESS) {
            printf("Error reading employees\n");
            return STATUS_ERROR;
        }
    }

    if (args.should_list) {
        list_employees(&header, employees);
    }

    return STATUS_SUCCESS;
}
