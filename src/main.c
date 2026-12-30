#include <stdio.h>
#include <unistd.h>

#define IMPLEMENTATION
#include "inc.h"

int main(int argc, char** argv) {
    int db_fd = -1;

    args_t args;
    db_header_t header;
    employee_t *employees = NULL;
    status_t op_status;

    op_status = parse_args(argc, argv, &args);
    if (op_status != STATUS_SUCCESS) return STATUS_ERROR;

    if (args.is_new_file) {
        db_fd = create_db_file(args.file_path);
        if (db_fd < 0) {
            printf("Error creating new database file.\n");
            return STATUS_ERROR;
        }
        init_db_header(&header);
        printf("Created new database file \"%s\" successfully\n", args.file_path);
    } else {
        db_fd = open_db_file(args.file_path);
        if (db_fd < 0) {
            printf("Error opening database file\n");
            return STATUS_ERROR;
        }
        op_status = read_db_header(db_fd, &header);
        if (op_status != STATUS_SUCCESS) {
            printf("Error reading database header\n");
            return STATUS_ERROR;
        }
        op_status = validate_db_header(&header);
        if (op_status != STATUS_SUCCESS) {
            printf("Error validating database header\n");
            return STATUS_ERROR;
        }
        if (header.count > 0) {
            op_status = read_employees(db_fd, &header, &employees);
            if (op_status != STATUS_SUCCESS) {
                printf("Error reading employees\n");
                return STATUS_ERROR;
            }
        }
    }

    if (args.add_str != NULL) {
        op_status = add_employee(db_fd, &header, &employees, args.add_str);
        if (op_status != STATUS_SUCCESS) {
            printf("Error adding new employee\n");
            return STATUS_ERROR;
        }
    }

    if (args.update_str != NULL) {
        if (args.name_str == NULL) {
            printf("Provide the name of the employee to edit.\n");
            print_usage(argv);
            return STATUS_ERROR;
        }
        op_status = update_employee(db_fd, &header, &employees, args.name_str, args.update_str);
        if (op_status != STATUS_SUCCESS) {
            printf("Error updating employee\n");
            return STATUS_ERROR;
        }
    }

    if (args.should_remove) {
        if (args.name_str == NULL) {
            printf("Provide the name of the employee to edit.\n");
            print_usage(argv);
            return STATUS_ERROR;
        }
        op_status = remove_employee(db_fd, &header, &employees, args.name_str);
        if (op_status != STATUS_SUCCESS) {
            printf("Error removing employee\n");
            return STATUS_ERROR;
        }
    }

    if (args.should_write) {
        op_status = write_db(db_fd, &header, employees);
        if (op_status != STATUS_SUCCESS) {
            printf("Error writing employee data\n");
            return STATUS_ERROR;
        }
    }

    if (args.should_read) {
        long seek_status = lseek(db_fd, SEEK_SET, 0);
        if (seek_status == -1) {
            perror("lseek");
            return STATUS_ERROR;
        }
        op_status = read_db_header(db_fd, &header);
        if (op_status != STATUS_SUCCESS) {
            printf("Error reading database header\n");
            return STATUS_ERROR;
        }
        op_status = read_employees(db_fd, &header, &employees);
        if (op_status != STATUS_SUCCESS) {
            printf("Error reading employees\n");
            return STATUS_ERROR;
        }
    }

    if (args.should_list) {
        list_employees(&header, employees);
    }

    return STATUS_SUCCESS;
}
