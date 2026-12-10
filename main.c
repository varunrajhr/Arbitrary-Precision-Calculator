#include <stdio.h>
#include "apc.h"

int main(int argc, char *argv[])
{
    if(argc == 2 && strcmp(argv[1], "-h") == 0)
    {
        help();
        return 0;
    }
    if(argc < 4)
    {
        printf("Not enough arguments\n");
        printf("Use -h for help\n");
        return 1;
    }
    if(argc > 4)
    {
        printf("Too many arguments\n");
        printf("Use -h for help\n");
        return 2;
    }

    if(validate_arguments(argc, argv) == FAILURE)
    {
        printf("Invalid Expression\n");
        printf("Use -h for help\n");
        return 3;
    }

    DLL *head[2];
    DLL *tail[2];
    if(create_operand_dll(&head[0], &tail[0], argv[1]) == FAILURE)
        return 4;
    if(create_operand_dll(&head[1], &tail[1], argv[3]) == FAILURE)
        return 5;

    DLL *res_head = NULL;
    DLL *res_tail = NULL;

    switch(*argv[2])
    {
        case '+':
            if(add(head[0], tail[0], head[1], tail[1], &res_head, &res_tail) == FAILURE)
            {
                printf("Add function failed\n");
                return 6;
            }
            break;
        case '-':
            if(sub(head[0], tail[0], head[1], tail[1], &res_head, &res_tail) == FAILURE)
            {
                printf("Sub function failed\n");
                return 7;
            }
            break;
        case 'x':
            if(mul(head[0], tail[0], head[1], tail[1], &res_head, &res_tail) == FAILURE)
            {
                printf("Mul function failed\n");
                return 8;
            }
            break;
        case '/':
            int ret;
            if((ret = divide(head[0], tail[0], head[1], tail[1], &res_head, &res_tail)) == FAILURE)
            {
                printf("Divide function failed\n");
                return 9;
            }
            else if(ret == 2)
            {
                printf("Cannot divide by zero!\n");
                return 10;
            }
            break;
    }

    print_number(res_head);
    printf("\n");
    delete_list(&head[0], &tail[0]);
    delete_list(&head[1], &tail[1]);
    delete_list(&res_head, &res_tail);

    return 0;
}