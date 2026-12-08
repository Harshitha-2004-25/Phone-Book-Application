#include "contact.h"

static void display_menu(void)
{
    printf("\n");
    printf("--------------- PHONE BOOK MENU ---------------\n");
    printf("C/c : Create a new contact\n");
    printf("P/p : Print all contacts\n");
    printf("D/d : Delete a contact\n");
    printf("F/f : Find a contact\n");
    printf("E/e : Edit a contact\n");
    printf("S/s : Save contacts to file\n");
    printf("Q/q : Quit from app\n");
    printf("-----------------------------------------------\n");
}

int main(void)
{
    Contact *head = NULL;
    char choice[20];

    if (!load_contacts(&head))
    {
        free_contacts(head);
        return 1;
    }

    for (;;)
    {
        display_menu();
        read_line("Enter your choice: ", choice, sizeof(choice));

        switch (choice[0])
        {
            case 'c':
            case 'C':
                create_contact(&head);
                break;

            case 'p':
            case 'P':
                print_contacts(head);
                break;

            case 'd':
            case 'D':
                delete_contact(&head);
                break;

            case 'f':
            case 'F':
                find_contact(head);
                break;

            case 'e':
            case 'E':
                edit_contact(head);
                break;

            case 's':
            case 'S':
                save_contacts(head);
                break;

            case 'q':
            case 'Q':
                save_contacts(head);
                free_contacts(head);
                printf("Thank you for using Phone Book App.\n");
                return 0;

            default:
                printf("Invalid choice. Please select a valid option.\n");
        }
    }
}

