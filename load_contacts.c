#include "contact.h"
#include <stdlib.h>

int load_contacts(Contact **head)
{
    FILE *fp = fopen(DATA_FILE, "rb");
    ContactData data;
    Contact *node, *last = NULL;
    int loaded = 0;

    if (fp == NULL)
        return 1; /* First run: file does not exist yet. */

    while (fread(&data, sizeof(ContactData), 1, fp) == 1)
    {
        /* Basic validation protects the linked list from invalid file data. */
        if (data.name[0] == '\0' ||
            data.phone_count < 0 || data.phone_count > MAX_PHONES ||
            data.email_count < 0 || data.email_count > MAX_EMAILS)
            continue;

        data.name[NAME_LEN - 1] = '\0';
        data.address[ADDRESS_LEN - 1] = '\0';

        node = (Contact *)malloc(sizeof(Contact));
        if (node == NULL)
        {
            printf("Memory allocation failed while loading contacts.\n");
            fclose(fp);
            return 0;
        }

        node->data = data;
        node->next = NULL;

        if (*head == NULL)
            *head = node;
        else
            last->next = node;

        last = node;
        loaded++;
    }

    fclose(fp);
    printf("%d contact(s) loaded from file.\n", loaded);
    return 1;
}

