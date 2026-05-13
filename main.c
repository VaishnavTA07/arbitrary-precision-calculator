/*
NAME : VAISHNAV T.A
DATE : 9/4/2026
DESCRIPTION : Arbitrary Precision Calculator (APC) implemented using doubly linked lists to perform arithmetic operations on large integers 
beyond standard data type limits. This project performs addition, subtraction, multiplication, and division on large numbers using a linked list.
*/


#include "apc.h"

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL;
    node *head2 = NULL, *tail2 = NULL;
    node *headR = NULL, *tailR = NULL;

    // Header
    printf("\n========================================\n");
    printf("   ARBITRARY PRECISION CALCULATOR (APC)\n");
    printf("========================================\n");

    // Validation
    if (cla_validation(argc, argv) != SUCCESS)
    {
        printf("Error: Invalid Input\n");
        printf("Usage  : ./a.out <num1> <operator> <num2>\n");
        printf("Example: ./a.out 1234 + 5678\n");
        return FAILURE;
    }


    // Extract signs
    char sign1 = '+', sign2 = '+';


    // Extract sign from input and separate numeric part
    char *num1 = argv[1];
    char *num2 = argv[3];

    if(num1[0] == '-' || num1[0] == '+')
    {
        sign1 = num1[0];
        num1++;
    }

    if(num2[0] == '-' || num2[0] == '+')
    {
        sign2 = num2[0];
        num2++;
    }

    // Convert numeric strings into linked list representation
    create_list(num1, &head1, &tail1);
    create_list(num2, &head2, &tail2);

    char oper = argv[2][0];

    // Input Display
    printf("\nInput:\n");
    printf("   Operand 1 : %s\n", argv[1]);
    printf("   Operator  : %c\n", oper);
    printf("   Operand 2 : %s\n", argv[3]);

    printf("\nResult:\n   ");

    switch (oper)
    {
        case '+':
        {

            // Same sign → perform addition
            // Different sign → perform subtraction based on magnitude
            printf("Addition       : ");

            char result_sign = '+';

            //if both signs are same do addition
            if(sign1 == sign2)
            {
                addition(tail1, tail2, &headR, &tailR);
                result_sign = sign1;
            }

            //compare which operand is larger and decide the sign
            else
            {
                int cmp = compare_list(head1, head2);

                if(cmp == OPERAND1)
                {
                    subtraction(tail1, tail2, &headR, &tailR);
                    result_sign = sign1;
                }
                else if(cmp == OPERAND2)
                {
                    subtraction(tail2, tail1, &headR, &tailR);
                    result_sign = sign2;
                }
                else
                {
                    printf("0\n");
                    break;
                }
            }

            remove_pre_zeros(&headR);

            if(result_sign == '-')
                printf("-");
            print_list(headR);

            break;
        }
            

        case '-':
        {

            // Different sign → convert to addition
            // Same sign → perform subtraction based on magnitude comparison
            printf("Subtraction    : ");

            char result_sign = '+';


            //if signs of both operands are different do addition
            if(sign1 != sign2)
            {
                addition(tail1, tail2, &headR, &tailR);
                result_sign = sign1;
            }

            //do substraction
            else
            {
                int cmp = compare_list(head1, head2);

                if(cmp == OPERAND1)
                {
                    subtraction(tail1, tail2, &headR, &tailR);
                    result_sign = sign1;
                }
                else if(cmp == OPERAND2)
                {
                    subtraction(tail2, tail1, &headR, &tailR);

                    // opposite sign of sign1
                    if(sign1 == '+')
                        result_sign = '-';
                    else
                        result_sign = '+';
                }
                else
                {
                    printf("0\n");
                    break;
                }
            }

            remove_pre_zeros(&headR);

            if(result_sign == '-')
                printf("-");
            print_list(headR);

            break;
        }

       case 'x':
        case 'X':
        {

            // Multiply magnitudes and decide sign based on operand signs


            printf("Multiplication : ");

            multiplication(tail1, tail2, &headR, &tailR);

            char result_sign = '+';

            if(sign1 != sign2)
                result_sign = '-';

            // handle zero
            if(headR && headR->data == 0 && headR->next == NULL)
            {
                print_list(headR);
                break;
            }

            if(result_sign == '-')
                printf("-");

            print_list(headR);

            break;
        }

        case '/':
        {

            // Handle division with zero check and sign adjustment
            printf("Division       : ");

            if (head2 == tail2 && head2->data == 0)
            {
                printf("Error: Division by zero\n");
            }
            else if (compare_list(head1, head2) == OPERAND2)
            {
                printf("0\n");
            }
            else
            {
                division(head1, head2, &headR, &tailR);

                char result_sign = '+';

                if(sign1 != sign2)
                    result_sign = '-';

                // handle zero
                if(headR && headR->data == 0 && headR->next == NULL)
                {
                    print_list(headR);
                    break;
                }

                if(result_sign == '-')
                    printf("-");

                print_list(headR);
            }

            break;
        }

        default:
            printf("Error: Invalid operator\n");
    }

    printf("\n========================================\n\n");

    return SUCCESS;
}