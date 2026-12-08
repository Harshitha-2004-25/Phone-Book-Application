#include "contact.h"

void print_contacts(const Contact *head)
{
    int i, count = 0;

    if (head == NULL)
    {
        printf("Phone book is empty.\n");
        return;
    }

    printf("\n========== ALL CONTACTS ==========\n");

    while (head != NULL)
    {
        count++;
        printf("\nContact %d\n", count);
        printf("Name    : %s\n", head->data.name);

        for (i = 0; i < head->data.phone_count; i++)
            printf("Phone %d : %s\n", i + 1, head->data.phones[i]);

        if (head->data.email_count == 0)
            printf("Email   : Not provided\n");
        else
            for (i = 0; i < head->data.email_count; i++)
                printf("Email %d : %s\n", i + 1, head->data.emails[i]);

        printf("Address : %s\n",
               head->data.address[0] ? head->data.address : "Not provided");
        printf("----------------------------------\n");

        head = head->next;
    }
}

