
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -pedantic
TARGET = phonebook

SOURCES = main.c utils.c create_contact.c print_contacts.c \
          find_contact.c delete_contact.c edit_contact.c \
          save_contacts.c load_contacts.c

OBJECTS = $(SOURCES:.c=.o)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)

%.o: %.c contact.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: clean

