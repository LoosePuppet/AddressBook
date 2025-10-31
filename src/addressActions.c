#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "addressBook.h"
#define DELIMITER ","

void load_addresses(FILE *file, struct AddressBook **list, int *count)
{
    char line[128];
    while(fgets(line, sizeof(line), file)){
	struct AddressBook *person = NULL;
	person = create_node_from_file(line);
	if(person != NULL){
	    add_node(list, person, count);
	}
    }
}

struct AddressBook *create_node_from_file(char *line)
{
    struct AddressBook *person = NULL;
    char *name = strtok(line, DELIMITER);
    char *surname = strtok(NULL, DELIMITER);
    char *email = strtok(NULL, DELIMITER);
    char *phone = strtok(NULL, DELIMITER);

    person = create_node(name, surname, email, phone);

    return person;
}

struct AddressBook *create_node(char *name, char *surname, char *email, char *phone)
{
    struct AddressBook *person = NULL;
    person = (struct AddressBook *)malloc(sizeof(struct AddressBook));
    if (person == NULL)
	return NULL;
    strcpy(person->name, name);
    strcpy(person->surname, surname);
    strcpy(person->email, email);
    strcpy(person->phone, phone);
    person->next = NULL;
    return person;
}

void add_node(struct AddressBook **list, struct AddressBook *node, int *count)
{
    struct AddressBook *tmp = *list;
    if(tmp == NULL){
	*list = node;
	return;
    }

    while(tmp->next != NULL)
	tmp = tmp->next;

    tmp->next = node;
}

void add_node_at_index(struct AddressBook **list, struct AddressBook *node, const int index, int *count)
{
    struct AddressBook *tmp = *list;
    int i;
    for(i = 0; i < index-1; i++){
	tmp = tmp->next;
    }
    struct AddressBook *next = tmp->next;
    tmp->next = node;
    node->next = next;
    *count++;
}

void delete_all_addresses(struct AddressBook **list)
{
    struct AddressBook *to_delete = *list;
    while(*list != NULL){
	*list = (*(list))->next;
	free(to_delete);
	to_delete = *list;
    }
}

void delete_address_at_index(struct AddressBook **list, const int index)
{
    struct AddressBook *tmp = *list;
    for(int i = 0; i < index-1; i++){
	tmp = tmp->next;
    }
    struct AddressBook *to_delete = tmp->next;
    tmp->next = to_delete->next;
    free(to_delete);
}

void print_all_addresses(struct AddressBook *list)
{
    struct AddressBook tmp = *list;
    while(tmp != NULL){
	printf("%s %s %s %s\n", tmp->name, tmp->surname, tmp->email, tmp->phone);
	tmp = tmp->next;
    }
}

void print_address(struct AddressBook address)
{
    printf("%s %s %s %s\n", address->name, address->surname, address->email, address->phone);
}
