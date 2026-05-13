#include "apc.h"

int cla_validation(int argc, char *argv[])
{
    if(argc!=4)
    {
        printf("Invalid number of arguments !..\n");
        return FAILURE;
    }

    if(is_number(argv[1])!=SUCCESS)
    {
        printf("INVALID FIRST OPERAND INPUT!\n");
        return FAILURE;
    }
    if(is_number(argv[3])!=SUCCESS)
    {
        printf("INVALID SECOND OPERAND INPUT!\n");
        return FAILURE;
    }
    if(argv[2][0]!='+' && argv[2][0]!='-' && argv[2][0]!='x' && argv[2][0]!='X' && argv[2][0]!='/')
    {
        printf("Invalid operator!\n");
        return FAILURE;
    }
    return SUCCESS;
}


int is_number(char *str)
{
    int i=0;
    if(str[0] == '-' || str[0] == '+')
    i++;

    while(str[i])
    {
        if(str[i]>='0' && str[i]<='9')
            i++;
        else
        {
            printf("Invalid input!...\n");
            return FAILURE;
        }
    }
    return SUCCESS;
}

void create_list(char *opr, node **head, node **tail)
{
    for(int i = 0;opr[i] != '\0';i++)
    {
          if(!(insert_last( head, tail,opr[i]-'0')))
          {
            printf("Operation Failed\n");
            return ;
          }
    }
}

int compare_list(node *head1, node *head2)
{
    int list_length_1=list_len(head1);

    int list_length_2=list_len(head2);

    if(list_length_1>list_length_2)
    return OPERAND1;

    else if(list_length_2>list_length_1)
    return OPERAND2;

    else{
        node *temp1=head1;
        node *temp2=head2;

        while (temp1!=NULL && temp2!=NULL)
        {
            if(temp1->data>temp2->data)
            return OPERAND1;

            else if(temp2->data>temp1->data)
            return OPERAND2;

            temp1=temp1->next;
            temp2=temp2->next;
        }
        

    }

    return SAME;
}

int list_len(node *head)
{
    if(head==NULL)
    return 0;

    int count=0;
    node *temp=head;
    while(temp!=NULL)
    {
        count++;
        temp=temp->next;
    }
    return count;
}

int insert_last(node **head, node **tail, int data)
{
     node *new = malloc(sizeof(node));
  
  if(new == NULL)
  {
      return FAILURE;
  }
  
  new -> prev = NULL;
  new -> data = data;
  new -> next = NULL;
  
  if(*head == NULL)
  {
      *head=new;
      *tail=new;
      return SUCCESS;
  }
  
  (*tail)->next = new;
  new -> prev = *tail;
  *tail = new;
  return SUCCESS;
}


int insert_first(node **head, node **tail, int data)
{
    node *new=malloc(sizeof(node));

    if(new==NULL)
    {
        return FAILURE;
    }

    new->prev=NULL;
    new->data=data;
    new->next=NULL;

    if (*head==NULL)
    {
        /* code */
        *head=new;
        *tail=new;
        return SUCCESS;
    }

    new->next=*head;
    (*head)->prev = new;
    *head=new;
    return SUCCESS;

    
}

int delete_list(node **head, node **tail)
{
    node *temp = *head;

    while (temp != NULL)
    {
        node *next = temp->next;  // store next node
        free(temp);               // free current node
        temp = next;              // move to next
    }

    *head = NULL;
    *tail = NULL;

    return SUCCESS;
}

void print_list(node *head)
{
	/* Cheking the list is empty or not */
	if (head == NULL)
	{
		printf("INFO : List is empty\n");
	}
	else
	{
	    //printf("Head -> ");
	    while (head)		
	    {
		    /* Printing the list */
		    printf("%d", head -> data);

		    /* Travering in forward direction */
		    head = head -> next;
		    // if (head)
		    //     printf("> ");
	    }
    	//printf(" Tail\n");
        printf("\n");
    }
}

void remove_pre_zeros(node **head)
{
    if(*head == NULL)
        return;

    node *temp = *head;

    while(temp != NULL && temp->data == 0)
        temp = temp->next;

    if(temp == NULL)   // all zeros
    {
        (*head)->next = NULL;
        (*head)->prev = NULL;
        return;
    }

    temp->prev = NULL;
    *head = temp;
}


