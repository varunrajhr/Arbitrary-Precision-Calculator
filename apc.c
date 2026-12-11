#include "apc.h"

bool is_operator(char ch)
{
    if(ch == '+' || ch == '-' || ch == 'x' || ch == '/')
        return true;
    return false;
}

void help()
{
    printf("USAGE:\n");
    printf("    ./apc.exe <operand1> <operator> <operand2>\n");
    printf("OPERATORS:\n");
    printf("    Addition:           +\n");
    printf("    Subtraction:        -\n");
    printf("    Multiplication:     x\n");
    printf("    Division:           /\n");
}

Status validate_arguments(int argc, char *argv[])
{
    // Check Operator
    if(strlen(argv[2]) != 1 || is_operator(*argv[2]) == false)
        return FAILURE;

    // Check Operands
    for(int i = 1; i < argc; i+=2)
    {
        char *temp = argv[i];
        if(*temp == '-' || *temp == '+')
            temp++;
        while(*temp)
        {
            if(isdigit(*temp) == 0)
                return FAILURE;
            temp++;
        }
    }

    return SUCCESS;
}

Status create_operand_dll(DLL **head, DLL **tail, char *or_str){
    int minus = 1;

    if(*or_str == '-')
    {
        or_str++;
        minus = -1;
    }
    else if(*or_str == '+')
        or_str++;

    while(*or_str)
    {
        if(insert_at_last(head, tail, (*or_str)-'0') == FAILURE)
        {
            printf("Creating double linked list for operand failed\n");
            return FAILURE;
        }
        or_str++;
    }

    remove_zero(head);
    (*head)->data *= minus;

    return SUCCESS;
}

void print_number(DLL *head)
{
    while(head)
    {
        printf("%d", head->data);
        head = head->next;
    }
}

bool check_equal(DLL *tail1, DLL *tail2)
{
    while(tail1->prev && tail2->prev)
    {
        tail1 = tail1->prev;
        tail2 = tail2->prev;
    }

    if(tail1->prev)
        return false;
    if(tail2->prev)
        return true;

    while(tail1 && tail2)
    {
        if(tail1->data != tail2->data)
            return false;
        tail1 = tail1->next;
        tail2 = tail2->next;
    }

    return true;
}

bool check_greater(DLL *tail1, DLL *tail2)
{
    while(tail1->prev && tail2->prev)
    {
        tail1 = tail1->prev;
        tail2 = tail2->prev;
    }

    if(tail1->prev)
        return false;
    if(tail2->prev)
        return true;
    
    while(tail1 && tail2)
    {
        if(tail1->data > tail2->data)
            return false;
        if(tail1->data < tail2->data)
            return true;
        tail1 = tail1->next;
        tail2 = tail2->next;
    }
    
    return false;
}

void remove_zero(DLL **head)
{
    while((*head)->next && (*head)->data == 0)
    {
        DLL *temp = *head;
        (*head) = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }
}