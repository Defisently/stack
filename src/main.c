#include <stdio.h>
#include "io.h"
#include "commands.h"
#include "stack_logic.h"
#include <stdbool.h>
#include <math.h>
#include "tests.h"


int main(void){
    bool flag = true;
    int *buf = NULL;
    int buf_num = 0;
    struct stack s;
    init_stack(&s);
    #ifdef TESTS
        return tests();
    #else
        while (flag) {
            int command = NAN;
            if (input(&command, buf, &s) == SUCCESS){
                if (command == 6){
                    flag = false;
                    break;
                }
                operations(command, &s, buf_num);
            }
        }
    return 0;
    #endif
}
