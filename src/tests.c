#include <stdio.h>
#include "io.h"
#include "commands.h"
#include <stdlib.h>
#include <string.h>
#include "stack_logic.h"

long get_file_size(FILE *fp);
ERROR_CODES read_and_check(char *line, struct stack *self);

ERROR_CODES tests(void){

    struct stack self;
    FILE *fp = fopen("tests.txt", "r");
    SOFT_ASSERT(!fp, "File not opened\n", return FILE_NOT_OPENED);

    long buffer_size = get_file_size(fp);
    SOFT_ASSERT(buffer_size < 0, "Invalid buffer size\n", return INVALID_BUFFER_SIZE);

    char *buffer = calloc(buffer_size + 1, sizeof(char));
    if (buffer == NULL){
        fclose(fp);
        return INVALID_MEMORY_ALLOC;
    }

    size_t read = fread(buffer, sizeof(char), buffer_size, fp);
    fclose(fp);

    char *saveptr = NULL;
    char *line = strtok_r(buffer, "\n", &saveptr);

    while (line != NULL){

        ERROR_CODES res = read_and_check(line, &self);

        line = strtok_r(NULL, "\n", &saveptr);
     }
    free(buffer);
    return SUCCESS;
}


long get_file_size(FILE *fp){
    if (fseek(fp, 0, SEEK_END) != 0)
        return -1;
    long size = ftell(fp);
    rewind(fp);

    return size;
}


ERROR_CODES read_and_check(char *line, struct stack *self){
    SOFT_ASSERT(line == NULL, "Invalid file input", return INVALID_FILE_INPUT);

    int command = 0;
    init_stack(self);

    ERROR_CODES res = input(&command, line, self);

    free(self->stack);
    self->stack = NULL;
    return res;
}


int main(void){
    tests();
    return 0;
}
