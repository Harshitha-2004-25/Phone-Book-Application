#include "contact.h"

void find_contact(const Contact *head)
{
    char name[NAME_LEN];
    int i;

    read_line("Enter the contact name to search: ", name, sizeof(name));

    while (head != NULL)
    {
        if (string_equal_ignore_case(head->data.name, name))
        {
            printf("\nContact found.\n");
            printf("Name    : %s\n", head->data.name);

            for (i = 0; i < head->data.phone_count; i++)
                printf("Phone %d : %s\n", i + 1, head->data.phones[i]);

            for (i = 0; i < head->data.email_count; i++)
                printf("Email %d : %s\n", i + 1, head->data.emails[i]);

            printf("Address : %s\n",
                   head->data.address[0] ? head->data.address : "Not provided");
            return;
        }
        head = head->next;
    }

    printf("Contact not found.\n");
}

