#include "apc.h"

void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1 = tail1;
    node *temp2 = tail2;

    int borrow = 0;

    // Traverse from least significant digit
    while(temp1 != NULL || temp2 != NULL)
    {
        int val1 = (temp1 != NULL) ? temp1->data : 0;          
        int val2 = (temp2 != NULL) ? temp2->data : 0;

        // Apply previous borrow
        val1 = val1 - borrow;

        // If val1 < val2, take borrow from next digit
        if(val1 < val2)
        {
            val1 = val1 + 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        int res = val1 - val2;

        // Insert result at front to maintain order
        if(insert_first(headR, tailR, res) != SUCCESS)
        {
            printf("Subtraction failed\n");
            return;
        }

        if(temp1 != NULL)
            temp1 = temp1->prev;

        if(temp2 != NULL)
            temp2 = temp2->prev;
    }
}