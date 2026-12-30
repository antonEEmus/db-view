#ifndef DB_VIEW_DB_H
#define DB_VIEW_DB_H

#include <stdint.h>
#include "../common.h"

#define HEADER_MAGIC_VALUE 0xDB

typedef struct db_header_t {
    uint16_t magic_value;
    uint16_t version;
    uint16_t count;
    uint32_t file_size;
} db_header_t;

typedef struct employee_t {
    char name[256];
    char address[256];
    uint32_t salary;
} employee_t;

void init_db_header(db_header_t *header);
status_t validate_db_header(const db_header_t *header);
status_t read_db_header(int db_fd, db_header_t *header);
status_t read_employees(int db_fd, const db_header_t *header, employee_t **employees_out);
status_t add_employee(int db_fd, db_header_t *header, employee_t **employees_ptr, char *add_str);
status_t update_employee(int db_fd, db_header_t *header, employee_t **employees, char *name, char *update_str);
status_t remove_employee(int db_fd, db_header_t *header, employee_t **employees_ptr, char *name);
status_t write_db(int db_fd, db_header_t *header, employee_t *employees);
void list_employees(const db_header_t *header, employee_t *employees);

#endif //DB_VIEW_DB_H
