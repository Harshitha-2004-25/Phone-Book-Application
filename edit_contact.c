#include "contact.h"
#include <string.h>

void edit_contact(Contact *head)
{
    char name[NAME_LEN];
    char new_name[NAME_LEN];
    Contact *contact;
    int choice, index;

    read_line("Enter the contact name to edit: ", name, sizeof(name));
    contact = find_contact_node(head, name);

    if (contact == NULL)
    {
        printf("Contact not found.\n");
        return;
    }

    printf("\n1. Change name\n");
    printf("2. Change an existing phone number\n");
    printf("3. Add another phone number\n");
    printf("4. Change an existing email\n");
    printf("5. Add another email\n");
    printf("6. Change address\n");

    choice = read_int("Enter your choice: ", 1, 6);

    switch (choice)
    {
        case 1:
            read_line("Enter new name: ", new_name, sizeof(new_name));
            if (new_name[0] == '\0')
            {
                printf("Name cannot be empty.\n");
                break;
            }
            if (!string_equal_ignore_case(contact->data.name, new_name) &&
                name_exists(head, new_name))
            {
                printf("Another contact already uses this name.\n");
                break;
            }
            strcpy(contact->data.name, new_name);
            printf("Name updated successfully.\n");
            break;

        case 2:
            if (contact->data.phone_count == 0)
            {
                printf("No phone numbers are available to change.\n");
                break;
            }
            for (index = 0; index < contact->data.phone_count; index++)
                printf("%d. %s\n", index + 1, contact->data.phones[index]);
            index = read_int("Select phone number: ", 1,
                             contact->data.phone_count) - 1;
            read_line("Enter new phone number: ", contact->data.phones[index],
                      sizeof(contact->data.phones[index]));
            printf("Phone number updated.\n");
            break;

        case 3:
            if (contact->data.phone_count == MAX_PHONES)
            {
                printf("Maximum phone number limit reached.\n");
                break;
            }
            read_line("Enter new phone number: ",
                      contact->data.phones[contact->data.phone_count],
                      sizeof(contact->data.phones[0]));
            if (contact->data.phones[contact->data.phone_count][0] != '\0')
            {
                contact->data.phone_count++;
                printf("Phone number added.\n");
            }
            break;

        case 4:
            if (contact->data.email_count == 0)
            {
                printf("No email IDs are available to change.\n");
                break;
            }
            for (index = 0; index < contact->data.email_count; index++)
                printf("%d. %s\n", index + 1, contact->data.emails[index]);
            index = read_int("Select email: ", 1, contact->data.email_count) - 1;
            read_line("Enter new email ID: ", contact->data.emails[index],
                      sizeof(contact->data.emails[index]));
            printf("Email updated.\n");
            break;

        case 5:
            if (contact->data.email_count == MAX_EMAILS)
            {
                printf("Maximum email limit reached.\n");
                break;
            }
            read_line("Enter new email ID: ",
                      contact->data.emails[contact->data.email_count],
                      sizeof(contact->data.emails[0]));
            if (contact->data.emails[contact->data.email_count][0] != '\0')
            {
                contact->data.email_count++;
                printf("Email added.\n");
            }
            break;

        case 6:
            read_line("Enter new address: ", contact->data.address,
                      sizeof(contact->data.address));
            printf("Address updated.\n");
            break;
    }
}

