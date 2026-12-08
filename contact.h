
#ifndef CONTACT_H
#define CONTACT_H

#include <stdio.h>

#define NAME_LEN 50
#define PHONE_LEN 20
#define EMAIL_LEN 60
#define ADDRESS_LEN 150
#define MAX_PHONES 5
#define MAX_EMAILS 5
#define DATA_FILE "contacts.dat"

typedef struct
{
    char name[NAME_LEN];
    int phone_count;
    char phones[MAX_PHONES][PHONE_LEN];
    int email_count;
    char emails[MAX_EMAILS][EMAIL_LEN];
    char address[ADDRESS_LEN];
} ContactData;

typedef struct Contact
{
    ContactData data;
    struct Contact *next;
} Contact;

/* Utility functions */
void read_line(const char *, char *, size_t);
int read_int(const char *, int, int);
int read_yes_no(const char *);
int string_equal_ignore_case(const char *, const char *);
Contact *find_contact_node(Contact *, const char *);
int name_exists(Contact *, const char *);
void free_contacts(Contact *);

/* Main operations */
void create_contact(Contact **);
void print_contacts(const Contact *);
void find_contact(const Contact *);
void delete_contact(Contact **);
void edit_contact(Contact *);
int save_contacts(const Contact *);
int load_contacts(Contact **);

#endif

