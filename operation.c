#include "apc.h"

Status add(DLL *head1, DLL *tail1, DLL *head2, DLL *tail2, DLL **res_head, DLL **res_tail)
{
    int minus = 1;
    if(head1->data < 0 && head2->data < 0)
    {
        head1->data *= -1;
        head2->data *= -1;
        minus = -1;
    }
    else if(head1->data < 0)
    {
        head1->data *= -1;
        sub(head2, tail2, head1, tail1, res_head, res_tail);
        return SUCCESS;
    }
    else if(head2->data < 0)
    {
        head2->data *= -1;
        sub(head1, tail1, head2, tail2, res_head, res_tail);
        return SUCCESS;
    }

    int carry = 0;
    while(tail1 && tail2)
    {
        int temp = tail1->data + tail2->data + carry;
        if(temp > 9)
        {
            carry = 1;
            temp %= 10;
        }
        else
            carry = 0;

        if(insert_at_first(res_head, res_tail, temp) == FAILURE)
        {
            printf("Creating double linked list for result failed\n");
            return FAILURE;
        }
        tail1 = tail1->prev;
        tail2 = tail2->prev;  
    }
    while(tail1)
    {
        int temp = tail1->data + carry;
        if(temp > 9)
        {
            carry = 1;
            temp %= 10;
        }
        else
            carry = 0;
        
        if(insert_at_first(res_head, res_tail, temp) == FAILURE)
        {
            printf("Creating double linked list for result failed\n");
            return FAILURE;
        }
        tail1 = tail1->prev;
    }
    while(tail2)
    {
        int temp = tail2->data + carry;
        if(temp > 9)
        {
            carry = 1;
            temp %= 10;
        }
        else
            carry = 0;
        
        if(insert_at_first(res_head, res_tail, temp) == FAILURE)
        {
            printf("Creating double linked list for result failed\n");
            return FAILURE;
        }
        tail2 = tail2->prev;
    }
    if(carry)
    {
        if(insert_at_first(res_head, res_tail, 1) == FAILURE)
        {
            printf("Creating double linked list for result failed\n");
            return FAILURE;
        }
    }
    
    remove_zero(res_head);

    (*res_head)->data *= minus;
    
    return SUCCESS;
}

Status sub(DLL *head1, DLL *tail1, DLL *head2, DLL *tail2, DLL **res_head, DLL **res_tail)
{
    if(head1->data < 0)
    {
        head1->data *= -1;
        add(head1, tail1, head2, tail2, res_head, res_tail);
        (*res_head)->data *= -1;
        return SUCCESS;
    }
    else if(head2->data < 0)
    {
        head2->data *= -1;
        add(head1, tail1, head2, tail2, res_head, res_tail);
        return SUCCESS;
    }

    int minus = 1;
    if(check_greater(tail1, tail2))
    {
        DLL *temp = tail1;
        tail1 = tail2;
        tail2 = temp;
        minus = -1;
    } 

    int borrow = 0;
    while(tail1 && tail2)
    {
        int op1 = tail1->data - borrow;
        int op2 = tail2->data;
        if(op1 < op2)
        {
            int sub = (op1 + 10) - op2;
            if(insert_at_first(res_head, res_tail, sub) == FAILURE)
            {
                printf("Creating double linked list for result failed\n");
                return FAILURE;
            }
            borrow = 1;
        }
        else
        {
            int sub = op1 - op2;
            if(insert_at_first(res_head, res_tail, sub) == FAILURE)
            {
                printf("Creating double linked list for result failed\n");
                return FAILURE;
            }
            borrow = 0;
        }
        tail1 = tail1->prev;
        tail2 = tail2->prev;
    }
    while(tail1)
    {
        int op1 = tail1->data - borrow;
        if(op1 < 0)
        {
            int sub = (op1 + 10);
            if(insert_at_first(res_head, res_tail, sub) == FAILURE)
            {
                printf("Creating double linked list for result failed\n");
                return FAILURE;
            }
            borrow = 1;
        }
        else
        {
            int sub = op1;
            if(insert_at_first(res_head, res_tail, sub) == FAILURE)
            {
                printf("Creating double linked list for result failed\n");
                return FAILURE;
            }
            borrow = 0;
        }
        tail1 = tail1->prev;
    }
    remove_zero(res_head);

    (*res_head)->data *= minus;

    return SUCCESS;
}

Status mul(DLL *head1, DLL *tail1, DLL *head2, DLL *tail2, DLL **res_head, DLL **res_tail)
{
    int minus = 1;
    if(head1->data < 0 && head2->data < 0)
    {
        head1->data *= -1;
        head2->data *= -1;
    }
    else if(head1->data < 0 )
    {
        head1->data *= -1;
        minus = -1;
    }
    else if(head2->data < 0)
    {
        head2->data *= -1;
        minus = -1;
    }
    DLL *temp1 = tail1;
    DLL *temp2 = tail2;
    while(temp1 && temp2)
    {
        temp1 = temp1->prev;
        temp2 = temp2->prev;
    }
    if(temp2)
    {
        temp1 = tail1;
        tail1 = tail2;
        tail2 = temp1;
    }

    int carry = 0;
    DLL *head[2] = {NULL};
    DLL *tail[2] = {NULL};
    temp1 = tail1;

    while(tail1)
    {
        int op1 = tail1->data;
        int op2 = tail2->data;
        int pro = (op1 * op2) + carry;
        if(pro > 9)
        {
            carry = pro / 10;
            pro %= 10;
        }
        else
            carry = 0;
        insert_at_first(&head[0], &tail[0], pro);
        tail1 = tail1->prev;
    }
    if(carry)
    {
        insert_at_first(&head[0], &tail[0], carry);
        carry = 0;
    }
    tail2 = tail2->prev;

    int zeros = 1;
    while(tail2)
    {
        tail1 = temp1;
        for(int i = 0; i < zeros; i++)
            insert_at_first(&head[1], &tail[1], 0);
        zeros++;
        while(tail1)
        {
            int op1 = tail1->data;
            int op2 = tail2->data;
            int pro = (op1 * op2) + carry;
            if(pro > 9)
            {
                carry = pro / 10;
                pro %= 10;
            }
            else    
                carry = 0;
            insert_at_first(&head[1], &tail[1], pro);
            tail1 = tail1->prev;
        }
        if(carry)
        {
            insert_at_first(&head[1], &tail[1], carry);
            carry = 0;
        }
        if(add(head[0], tail[0], head[1], tail[1], res_head, res_tail) == FAILURE)
            return FAILURE;
        delete_list(&head[0], &tail[0]);
        delete_list(&head[1], &tail[1]);
        head[0] = *res_head;
        tail[0] = *res_tail;
        *res_head = NULL;
        *res_tail = NULL;
        tail2 = tail2->prev;
    }
    *res_head = head[0];
    *res_tail = tail[0];
    if(carry)
        insert_at_first(res_head, res_tail, carry);
    (*res_head)->data *= minus;
    remove_zero(res_head);
    return SUCCESS;
}

Status divide(DLL *head1, DLL *tail1, DLL *head2, DLL *tail2, DLL **res_head, DLL **res_tail)
{
    if(head2->next == NULL && head2->data == 0)
        return 2;
    int minus = 1;
    if(head1->data < 0 && head2->data < 0)
    {
        head1->data *= -1;
        head2->data *= -1;
    }
    else if(head1->data < 0)
    {
        head1->data *= -1;
        minus = -1;
    }
    else if(head2->data < 0)
    {
        head2->data *= -1;
        minus = -1;
    }

    if(check_greater(tail1, tail2) == true)
    {
        insert_at_first(res_head, res_tail, 0);
        return SUCCESS;
    }

    DLL *R_head[2] = {NULL};
    DLL *R_tail[2] = {NULL};
    while(head1)
    {
        int flag = 0;
        do{
            if(flag)
                insert_at_last(res_head, res_tail, 0);
            flag = 1;
            insert_at_last(&R_head[0], &R_tail[0], head1->data);
            head1 = head1->next;
        }while(head1 && check_greater(tail2, R_tail[0]) == false && check_equal(tail2, R_tail[0]) == false);
        remove_zero(&R_head[0]);
        int count = 0;
        while(check_greater(tail2, R_tail[0]) || check_equal(tail2, R_tail[0]))
        {
            if(sub(R_head[0], R_tail[0], head2, tail2, &R_head[1], &R_tail[1]) == FAILURE)
                return FAILURE;
            delete_list(&R_head[0], &R_tail[0]);
            R_head[0] = R_head[1];
            R_tail[0] = R_tail[1];
            R_head[1] = NULL;
            R_tail[1] = NULL;
            count++;
        }
        insert_at_last(res_head, res_tail, count);
    }
    remove_zero(res_head);
    (*res_head)->data *= minus;
    return SUCCESS;
}