#include <stdio.h>
#include <string.h>

#include "addressBook.h"
#define DELIMITER ","

void load_addresses(const FILE *file, struct AddressBook **list)
{
    char line[128];
    while(fgets(line, sizeof(line), file)){
	struct AddressBook *person = NULL;
    }
}

struct AddressBook *create_node_from_file(const char *line)
{
    struct AddressBook *person = NULL;
    char *name = strtok(line, DELIMITER);
    char *surname = strtok(NULL, DELIMITER);
    char *email = strtok(NULL, DELIMITER);
    char *phone = strtok(NULL, DELIMITER);
}

struct AddressBook *create_node(char *name, char *surname, char *email, char *phone)
{
}
