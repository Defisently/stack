#include <stdio.h>
#include <string.h>
#include "commands.h"
#include "io.h"
#include <math.h>
#include "io.h"
#include <ctype.h>
#include <stdbool.h>


int input_clear(void){
    int c = '\0';
    while ((c = getchar()) != EOF && c != '\n'){
    }
    return c;
}

ERROR_CODES input(int *command, char *line, struct stack *self){
   int inp = NAN;
   if (line == NULL){
       printf("1 - push\n2 - pop\n3 - newsize\n4 - check size\n5 - print elements\n6 - exit\nEnter command: ");
       inp = scanf("%d", command);

       if (isalpha(inp) || inp != 1 || !strchr("123456", inp))
           SOFT_ASSERT((input_clear() == EOF || inp == EOF), "Incorrect input", return INVALID_INPUT);

   } else {
      char *com = strtok(line, " ");
       while (com != NULL){
           int num = NAN;
           if (sscanf(com, "%d", command) != 1){
               return INVALID_INPUT;
           }

           if (*command == 1 || *command == 3){
               com = strtok(NULL, " ");

               if (com == NULL || sscanf(com, "%d", &num) != 1){
                   return INVALID_INPUT;
               }
           }

           ERROR_CODES res = operations(*command, self, num);

           SOFT_ASSERT(res != SUCCESS, "Smth wrong", return SYSTEM_ERROR);

           if (*command == 6){
               return SUCCESS;
           }

           com = strtok(NULL, " ");
       }
       printf("~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
   }

   return SUCCESS;
}

