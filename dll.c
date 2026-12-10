#include "apc.h"

Status insert_at_last(DLL **head, DLL **tail, int data)
{
    DLL *new = malloc(sizeof(DLL));
    if(new == NULL)
        return FAILURE;
        
    new->data = data;
    new->next = NULL;
    if(*head == NULL)
    {
        *head = new;
        new->prev = NULL;
    }
    else
    {
        (*tail)->next = new;
        new->prev = *tail;
    }
    *tail = new;
    return SUCCESS;
}

Status insert_at_first(DLL **head, DLL **tail, int data)
{
    DLL *new = malloc(sizeof(DLL));
    if(new == NULL)
        return FAILURE;
    
    new->data = data;
    new->prev = NULL;
    if(*head == NULL)
    {
        new->next = NULL;
        *tail = new;
    }
    else
    {
        (*head)->prev = new;
        new->next = *head;
    }
    *head = new;
    return SUCCESS;
}

void delete_list(DLL **head, DLL **tail)
{
    while(*head)
    {
        DLL *temp = *head;
        (*head) = (*head)->next;
        free(temp);
    }
    *head = NULL;
    *tail = NULL;
}