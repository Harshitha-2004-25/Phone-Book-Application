#include "contact.h"
#include <stdlib.h>

void delete_contact(Contact **head)
{
    Contact *current = *head;
    Contact *previous = NULL;
    char name[NAME_LEN];

    read_line("Enter the contact name to delete: ", name, sizeof(name));

    while (current != NULL)
    {
        if (string_equal_ignore_case(current->data.name, name))
        {
            if (previous == NULL)
                *head = current->next;
            else
                previous->next = current->next;

            free(current);
            printf("Contact deleted successfully.\n");
            return;
        }

        previous = current;
        current = current->next;
    }

    printf("Contact not found.\n");
}

