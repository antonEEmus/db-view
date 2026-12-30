#include "../inc.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <string.h>

static status_t parse_employee(char *employee_str, employee_t *employee_out);

static int find_by_name(size_t count, employee_t *employees, char *name);

void init_db_header(db_header_t *header) {
    if (header == NULL) {
        return;
    }
    header->magic_value = HEADER_MAGIC_VALUE;
    header->version = 1;
    header->count = 0;
    header->file_size = sizeof(db_header_t);
}

status_t validate_db_header(const db_header_t *header) {
    if (header == NULL) return STATUS_BAD_INPUT;
    if (header->magic_value != HEADER_MAGIC_VALUE) {
        printf("Invalid db header magic value: %d\n", header->magic_value);
        return STATUS_ERROR;
    }
    if (header->version != 1) {
        printf("Invalid db version: %d\n", header->version);
        return STATUS_ERROR;
    }
    if (header->file_size != sizeof(db_header_t) + sizeof(employee_t) * header->count) {
        printf("Invalid db file size: %d\n", header->file_size);
        return STATUS_ERROR;
    }
    return STATUS_SUCCESS;
}

status_t read_db_header(int db_fd, db_header_t *header) {
    if (db_fd < 0) return STATUS_BAD_FD;
    if (header == NULL) return STATUS_BAD_INPUT;

    int bytes_read = read(db_fd, header, sizeof(db_header_t));
    if (bytes_read < 0) {
        perror("read");
        return STATUS_ERROR;
    }

    header->magic_value = ntohs(header->magic_value);
    header->version = ntohs(header->version);
    header->count = ntohs(header->count);
    header->file_size = ntohl(header->file_size);
    return STATUS_SUCCESS;
}

status_t read_employees(int db_fd, const db_header_t *header, employee_t **employees_out) {
    if (db_fd < 0) return STATUS_BAD_FD;
    if (header == NULL) return STATUS_BAD_INPUT;

    if (header->count == 0) {
        free(*employees_out);
        *employees_out = NULL;
        return STATUS_SUCCESS;
    }

    employee_t *employees = calloc(header->count, sizeof(employee_t));
    if (employees == NULL)
        return STATUS_MEMORY_FAILURE;

    int bytes_read = read(db_fd, employees, sizeof(employee_t) * header->count);
    if (bytes_read < 0) {
        perror("read");
        return STATUS_ERROR;
    }
    for (uint32_t i = 0; i < header->count; i++)
        employees[i].salary = ntohl(employees[i].salary);

    *employees_out = employees;
    return STATUS_SUCCESS;
}

void list_employees(const db_header_t *header, employee_t *employees) {
    if (header->count == 0) {
        printf("No employees found in this database file.\n");
        return;
    }

    printf("Total employee count: %d\n", header->count);
    printf("\n");
    for (int i = 0; i < header->count; i++) {
        printf("Employee %d\n", i + 1);
        printf("\t Name: %s\n", employees[i].name);
        printf("\t Address: %s\n", employees[i].address);
        printf("\t Salary (in USD): %d\n", employees[i].salary);
    }
}

status_t write_db(int db_fd, db_header_t *header, employee_t *employees) {
    if (db_fd < 0)
        return STATUS_BAD_FD;
    if (header == NULL)
        return STATUS_BAD_INPUT;

    size_t real_count = header->count;
    header->magic_value = htons(header->magic_value);
    header->version = htons(header->version);
    header->count = htons(header->count);
    header->file_size= htonl(sizeof(db_header_t) + sizeof(employee_t) * real_count);

    if (lseek(db_fd, SEEK_SET, 0) == -1) {
        perror("lseek");
        return STATUS_ERROR;
    }
    if (write(db_fd, header, sizeof(db_header_t)) != sizeof(db_header_t)) {
        perror("write");
        return STATUS_ERROR;
    }
    for (size_t i = 0; i < real_count; i++) {
        employees[i].salary = htonl(employees[i].salary);
        if (write(db_fd, &employees[i], sizeof(employee_t)) != sizeof(employee_t)) {
            perror("write");
            return STATUS_ERROR;
        }
    }

    return STATUS_SUCCESS;
}

status_t add_employee(int db_fd, db_header_t *header, employee_t **employees_ptr, char *add_str) {
    if (db_fd < 0) return STATUS_BAD_FD;
    if (header == NULL || employees_ptr == NULL || add_str == NULL) return STATUS_BAD_INPUT;

    employee_t *employees = *employees_ptr;
    employees = realloc(employees, sizeof(employee_t) * header->count + 1);
    if (employees == NULL) return STATUS_MEMORY_FAILURE;

    employee_t *new_employee = &employees[header->count];
    if (parse_employee(add_str, new_employee) != STATUS_SUCCESS) {
        printf("Error parsing new employee\n");
        return STATUS_ERROR;
    }
    *employees_ptr = employees;
    header->count++;

    return STATUS_SUCCESS;
}

status_t update_employee(int db_fd, db_header_t *header, employee_t **employees, char *name, char *update_str) {
    if (db_fd < 0) return STATUS_BAD_FD;
    if (header == NULL || employees == NULL || name == NULL || update_str == NULL) return STATUS_BAD_INPUT;

    int idx = find_by_name(header->count, *employees, name);
    if (idx < 0) {
        printf("Could not find employee with the name: %s\n", name);
        return STATUS_ERROR;
    }
    employee_t *new_employee = *employees + idx;

    if (parse_employee(update_str, new_employee) != STATUS_SUCCESS) {
        printf("Error parsing new employee\n");
        return STATUS_ERROR;
    }
    return STATUS_SUCCESS;
}

status_t remove_employee(int db_fd, db_header_t *header, employee_t **employees_ptr, char *name) {
    if (db_fd < 0) return STATUS_BAD_FD;
    if (header == NULL || employees_ptr == NULL || name == NULL) return STATUS_BAD_INPUT;
    employee_t *employees = *employees_ptr;

    int removed_idx = find_by_name(header->count, employees, name);
    if (removed_idx < 0) {
        printf("Could not find employee with the name: %s\n", name);
        return STATUS_ERROR;
    }

    employee_t *new_employees = calloc(header->count - 1, sizeof(employee_t));
    int idx = 0, new_idx = 0;
    while (idx < header->count) {
        if (idx != removed_idx) {
            new_employees[new_idx] = employees[idx];
            new_idx++;
        }
        idx++;
    }

    header->count--;
    *employees_ptr = new_employees;
    return STATUS_SUCCESS;
}

inline int find_by_name(size_t count, employee_t *employees, char *name) {
    for (unsigned int i = 0; i < count; i++)
        if (strcmp(name, employees[i].name) == 0) return i;
    return -1;
}

inline status_t parse_employee(char *employee_str, employee_t *employee_out) {
    char *name = strtok(employee_str, ",");
    if (name == NULL)
        return STATUS_ERROR;
    char *address = strtok(NULL, ",");
    if (address == NULL)
        return STATUS_ERROR;
    char *salary_str = strtok(NULL, ",");
    if (salary_str == NULL)
        return STATUS_ERROR;

    strncpy(employee_out->name, name, sizeof(employee_out->name) - 1);
    strncpy(employee_out->address, address, sizeof(employee_out->address) - 1);
    employee_out->salary = atoi(salary_str);
    return STATUS_SUCCESS;
}
