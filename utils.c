#include "contact.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

void read_line(const char *prompt, char *buffer, size_t size)
{
    int ch;
    size_t len;

    if (prompt != NULL)
        printf("%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL)
    {
        buffer[0] = '\0';
        return;
    }

    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n')
    {
        buffer[len - 1] = '\0';
    }
    else
    {
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
    }
}

int read_int(const char *prompt, int min, int max)
{
    char line[100];
    char *end;
    long value;

    for (;;)
    {
        read_line(prompt, line, sizeof(line));
        value = strtol(line, &end, 10);

        while (*end != '\0' && isspace((unsigned char)*end))
            end++;

        if (line[0] != '\0' && *end == '\0' && value >= min && value <= max)
            return (int)value;

        printf("Please enter a number between %d and %d.\n", min, max);
    }
}

int read_yes_no(const char *prompt)
{
    char answer[20];

    for (;;)
    {
        read_line(prompt, answer, sizeof(answer));
        if (answer[0] == 'y' || answer[0] == 'Y')
            return 1;
        if (answer[0] == 'n' || answer[0] == 'N')
            return 0;
        printf("Please enter Y or N.\n");
    }
}

int string_equal_ignore_case(const char *a, const char *b)
{
    while (*a && *b)
    {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return (*a == '\0' && *b == '\0');
}

Contact *find_contact_node(Contact *head, const char *name)
{
    while (head != NULL)
    {
        if (string_equal_ignore_case(head->data.name, name))
            return head;
        head = head->next;
    }
    return NULL;
}

int name_exists(Contact *head, const char *name)
{
    return find_contact_node(head, name) != NULL;
}

void free_contacts(Contact *head)
{
    Contact *temp;

    while (head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
}

