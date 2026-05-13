#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp2 = tail2;
    int zero = 0;

    while (temp2 != NULL)                           //right side operand
    {
        node *headR2 = NULL, *tailR2 = NULL;         //to store the product of each steps
        node *headAR = NULL, *tailAR = NULL;         //to store addition result temerorily

        node *temp1 = tail1;                         //left side operand keeps on resetting
        int carry = 0;

        //Insert zeros 
        for (int i = 0; i < zero; i++)
        {
            insert_first(&headR2, &tailR2, 0);
        }

        /* Multiply */
        while (temp1)
        {
            int prod = temp1->data * temp2->data + carry;

            insert_first(&headR2, &tailR2, prod % 10);          //we are storing the product result in headr2
            carry = prod / 10;

            temp1 = temp1->prev;
        }

        if (carry)
            insert_first(&headR2, &tailR2, carry);

        /* First time → directly assign */ 
        if (*headR == NULL)
        {
            *headR = headR2;
            *tailR = tailR2;
        }
        else
        {
            /* ADD previous result + new result */
            addition(*tailR, tailR2, &headAR, &tailAR);

            /* Delete old result */
            if(delete_list(headR, tailR)!=SUCCESS)
            printf("Deleting of the list headrR failed!\n");

            //for reuse purpose
            if(delete_list(&headR2, &tailR2)!=SUCCESS)
            printf("Deleting of the list headR2xx failed!\n");

            /* Update result */
            *headR = headAR;
            *tailR = tailAR;
        }

        /* Move to next digit */
        temp2 = temp2->prev;
        zero++;
    }
}