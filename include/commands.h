#pragma once

typedef enum {
    SUCCESS                 = 0,
    INVALID_SIZE_INPUT      = 1,
    INVALID_INPUT           = 2,
    INVALID_OPERATION_INPUT = 3,
    INVALID_PUSH_INPUT      = 4,
    EMPTY_STACK             = 5,
    FILE_NOT_OPENED         = 6,
    INVALID_BUFFER_SIZE     = 7,
    INVALID_MEMORY_ALLOC    = 8,
    SYSTEM_ERROR            = 9,
    INVALID_FILE_INPUT      = 10,
    
} ERROR_CODES;

struct stack;

int operations(int command, struct stack *self, int buf_num);

