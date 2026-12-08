#include "contact.h"

int save_contacts(const Contact *head)
{
    FILE *fp = fopen(DATA_FILE, "wb");

    if (fp == NULL)
    {
        perror("Unable to open contacts file for saving");
        return 0;
    }

    while (head != NULL)
    {
        if (fwrite(&head->data, sizeof(ContactData), 1, fp) != 1)
        {
            perror("Error writing contacts file");
            fclose(fp);
            return 0;
        }
        head = head->next;
    }

    fclose(fp);
    printf("All contacts saved successfully in %s.\n", DATA_FILE);
    return 1;
}

