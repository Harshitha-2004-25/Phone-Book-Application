
#include "contact.h"
#include <stdlib.h>

void create_contact(Contact **head)
{
    Contact *new_contact, *last;
    int i;

    new_contact = calloc(1, sizeof(Contact));

    if (new_contact == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    read_line("Enter contact name: ",
              new_contact->data.name, NAME_LEN);

    if (new_contact->data.name[0] == '\0')
    {
        printf("Name cannot be empty\n");
        free(new_contact);
        return;
    }

    if (name_exists(*head, new_contact->data.name))
    {
        printf("Duplicate contact not allowed\n");
        free(new_contact);
        return;
    }

    do
    {
        i = new_contact->data.phone_count;

        read_line("Enter phone number: ",
                  new_contact->data.phones[i], PHONE_LEN);

        if (new_contact->data.phones[i][0] == '\0')
            continue;

        new_contact->data.phone_count++;

        if (new_contact->data.phone_count == MAX_PHONES)
            break;

    } while (read_yes_no(
        "Add another phone number (Y/N)? "));

    while (new_contact->data.email_count < MAX_EMAILS &&
           read_yes_no("Do you want to add email (Y/N)? "))
    {
        i = new_contact->data.email_count;

        read_line("Enter email: ",
                  new_contact->data.emails[i], EMAIL_LEN);

        if (new_contact->data.emails[i][0] != '\0')
            new_contact->data.email_count++;
    }

    if (read_yes_no("Do you want to add address (Y/N)? "))
    {
        read_line("Enter address: ",
                  new_contact->data.address, ADDRESS_LEN);
    }

    new_contact->next = NULL;

    if (*head == NULL)
        *head = new_contact;
    else
    {
        last = *head;

        while (last->next != NULL)
            last = last->next;

        last->next = new_contact;
    }

    printf("Contact created successfully\n");
}

