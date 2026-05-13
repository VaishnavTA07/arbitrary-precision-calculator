#include "apc.h"

//we dont have access to tail_OPR2 we find here
node* get_tail(node *head)
{
    if(head == NULL)
        return NULL;

    while(head->next != NULL)
        head = head->next;

    return head;
}

void division(node *head_L1, node *head_OPR2, node **headR, node **tailR)
{
    node *head_OPR1 = NULL, *tail_OPR1 = NULL;
    node *tail_OPR2 = get_tail(head_OPR2);
    node *Li_temp = head_L1;

    node *head_SR = NULL, *tail_SR = NULL;

    // Step 1: Take first digit
    insert_last(&head_OPR1, &tail_OPR1, Li_temp->data);

    // Step 2: Make dividend >= divisor
    while(compare_list(head_OPR1, head_OPR2) == OPERAND2 && Li_temp->next != NULL)
    {
        Li_temp = Li_temp->next;
        insert_last(&head_OPR1, &tail_OPR1, Li_temp->data);
    }

    // Step 3: Division process
    while(Li_temp != NULL)
    {
        int count = 0;

        // Repeated subtraction
        while(compare_list(head_OPR1, head_OPR2) != OPERAND2)
        {
            subtraction(tail_OPR1, tail_OPR2, &head_SR, &tail_SR);

            delete_list(&head_OPR1, &tail_OPR1);

            head_OPR1 = head_SR;
            tail_OPR1 = get_tail(head_OPR1);

            remove_pre_zeros(&head_OPR1);
            tail_OPR1 = get_tail(head_OPR1);

            head_SR = NULL;
            tail_SR = NULL;

            count++;
        }

        // Store quotient digit
        insert_last(headR, tailR, count);

        // Bring next digit
        Li_temp = Li_temp->next;

        if(Li_temp != NULL)
        {
            insert_last(&head_OPR1, &tail_OPR1, Li_temp->data);
        }

        // Edge case: if remainder becomes NULL
        if(head_OPR1 == NULL)
        {
            insert_last(&head_OPR1, &tail_OPR1, 0);
            tail_OPR1 = get_tail(head_OPR1);
        }

        // If no more digits and remainder < divisor → stop
        if(Li_temp == NULL && compare_list(head_OPR1, head_OPR2) == OPERAND2)
        {
            break;
        }
    }

    // Remove leading zeros in quotient
    remove_pre_zeros(headR);
}
