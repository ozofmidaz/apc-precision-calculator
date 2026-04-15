/*******************************************************************************************************************************************************************
*Title			: Division
*Description		: This function performs division of two given large numbers and store the result in the resultant list.
*Prototype		: int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
			: tail1: Pointer to the last node of the first double linked list.
			: head2: Pointer to the first node of the second double linked list.
			: tail2: Pointer to the last node of the second double linked list.
			: headR: Pointer to the first node of the resultant double linked list.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "apc.h"
#include <stdlib.h>

int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
    if (*head1 == NULL || *head2 == NULL)
        return FAILURE;

    if ((*head2)->data == 0 && (*head2)->next == NULL)
        return FAILURE;

    int num1 = 0, num2 = 0;

    Dlist *temp = *head1;
    while (temp != NULL)
    {
        num1 = num1 * 10 + temp->data;
        temp = temp->next;
    }

    temp = *head2;
    while (temp != NULL)
    {
        num2 = num2 * 10 + temp->data;
        temp = temp->next;
    }

    int result = num1 / num2;

    *headR = NULL;
    *tailR = NULL;

    if (result == 0)
    {
        Dlist *new = malloc(sizeof(Dlist));
        new->data = 0;
        new->next = new->prev = NULL;
        *headR = *tailR = new;
        return SUCCESS;
    }

    while (result > 0)
    {
        Dlist *new = malloc(sizeof(Dlist));
        new->data = result % 10;
        new->prev = NULL;

        new->next = *headR;
        if (*headR != NULL)
            (*headR)->prev = new;
        else
            *tailR = new;

        *headR = new;

        result /= 10;
    }

    return SUCCESS;
}