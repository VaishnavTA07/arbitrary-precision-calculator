#include "apc.h"


void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1 = tail1;
    node *temp2 = tail2;
    int carry = 0;

    // Traverse from least significant digit (tail to head)
    while(temp1 != NULL || temp2 != NULL)
    {
        // Take digit or 0 if list is finished
        int val1 = (temp1 != NULL) ? temp1->data : 0;
        int val2 = (temp2 != NULL) ? temp2->data : 0;

        // Add digits along with carry
        int res = val1 + val2 + carry;

        int sum = res % 10;     // current digit
        carry = res / 10;       // carry for next iteration

        // Insert result at beginning to maintain correct order
        if(insert_first(headR, tailR, sum) != SUCCESS)
        {
            printf("Addition failed\n");
            return;
        }

        // Move towards more significant digits
        if(temp1 != NULL)
            temp1 = temp1->prev;

        if(temp2 != NULL)
            temp2 = temp2->prev;
    }

    // If carry remains after last addition
    if(carry)
    {
        insert_first(headR, tailR, carry);
    }
}