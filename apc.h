#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

typedef enum status{
    FAILURE = -1,
    SUCCESS = 0,
}Status;


typedef struct Node{
    int data;
    struct Node *prev;
    struct Node *next;
}DLL;

Status validate_arguments(int argc, char *argv[]);
Status create_operand_dll(DLL **head, DLL **tail, char*);

Status insert_at_last(DLL **head, DLL **tail, int data);
Status insert_at_first(DLL **head, DLL **tail, int data);
void delete_list(DLL **head, DLL **tail);
void remove_zero(DLL **head);

bool check_greater(DLL *tail1, DLL *tail2);
bool check_equal(DLL *tail1, DLL *tail2);
bool is_operator(char operator);

Status add(DLL *head1, DLL *tail1, DLL *head2, DLL *tail2, DLL **res_head, DLL **res_tail);
Status sub(DLL *head1, DLL *tail1, DLL *head2, DLL *tail2, DLL **res_head, DLL **res_tail);
Status mul(DLL *head1, DLL *tail1, DLL *head2, DLL *tail2, DLL **res_head, DLL **res_tail);
Status divide(DLL *head1, DLL *tail1, DLL *head2, DLL *tail2, DLL **res_head, DLL **res_tail);

void print_number(DLL *head);
void help();

#endif