#ifndef DB_VIEW_COMMON_H
#define DB_VIEW_COMMON_H

typedef enum status_t {
    STATUS_ERROR = -1,
    STATUS_SUCCESS = 0,
    STATUS_BAD_FD,
    STATUS_BAD_INPUT,
    STATUS_MEMORY_FAILURE,
} status_t;

#endif //DB_VIEW_COMMON_H
