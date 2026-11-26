#include "io.h"
#include "stack_logic.h"
#include <stdio.h>
#include <math.h>
#include "io.h"

int operations(int command, struct stack *self, int buf_num){
    ssize_t num = NAN;
    switch (command) {
        case 1: {
            if (buf_num != 0){
                push(self, (ssize_t)buf_num);
            } else {
                printf("Enter number that you want to push: ");
                if (scanf("%zd", &num) != 1) {
                    input_clear();
                    printf("Please, enter a number\n");
                    return INVALID_PUSH_INPUT;
                }
                push(self, num);
            }
            break;
        }
        case 2: {
           pop(self);
           break;
        }
        case 3: {
            if (buf_num != 0){
                new_size(self, (ssize_t)buf_num);
            } else {
                printf("Enter new size of stack: ");
                if (scanf("%zd", &num) != 1){
                    input_clear();
                    printf("Please, enter a number\n");
                }
                new_size(self, num);
            }
            break;
        }
        case 4: {
            check_size(self);
            break;
        }
        case 5: {
           print_el(self);
           break;
        }
        default:
                printf("Sorry, you run an incorrect command\n");
    }
    return 0;
}
