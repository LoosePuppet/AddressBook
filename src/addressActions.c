#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "addressBook.h"
#define DELIMITER ","

void load_addresses(FILE **file, struct AddressBook **list, int *count)
{
    char line[500];
    while(fgets(line, sizeof(line), *file)){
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
    person = (struct AddressBook*)malloc(sizeof(struct AddressBook));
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
    *count += 1;
}

void add_node_at_index(struct AddressBook **list, struct AddressBook *node, const int index, int *count)
{
    if (index == 0) {
        struct AddressBook *first = node;
        first->next = *list;
        *list = first;
        return;
    }
    struct AddressBook *tmp = *list;
    int i;
    for(i = 0; i < index-1; i++){
        tmp = tmp->next;
    }
    struct AddressBook *next = tmp->next;
    tmp->next = node;
    node->next = next;
    *count += 1;;
}

void delete_all_addresses(struct AddressBook **list, int *count)
{
    struct AddressBook *to_delete = *list;
    while(*list != NULL){
        *list = (*(list))->next;
        free(to_delete);
        to_delete = *list;
    }
    *count = 0;
}

void delete_address_at_index(struct AddressBook **list, const int index, int *count)
{
    if(index == 0){
        struct AddressBook *del = *list;
        *list = (*(list))->next;
        free(del);
        return;
    }
    struct AddressBook *tmp = *list;
    for(int i = 0; i < index-1; i++){
        tmp = tmp->next;
    }
    struct AddressBook *to_delete = tmp->next;
    tmp->next = to_delete->next;
    free(to_delete);
    *count -= 1;
}

void print_all_addresses(struct AddressBook *list)
{
    struct AddressBook *tmp = list;
    int i = 0;
    printf("List of saved addresses:\n");
    while(tmp != NULL){
        print_address(tmp, i);
        tmp = tmp->next;
        i++;
    }
}

void print_address(struct AddressBook *address, const int index)
{
    printf("%d - %s  %s  %s  %s", index, address->name, address->surname, address->email, address->phone);
}

struct AddressBook *find_address_by_index(struct AddressBook *list, const int index)
{
    struct AddressBook *tmp = list;
    for(int i = 0; i < index; i++){
	    tmp = tmp->next;
    }
    return tmp;
}

void addrbcpy(struct AddressBook *dest, struct AddressBook *sourc)
{
    strcpy(dest->name, sourc->name);
    strcpy(dest->surname, sourc->surname);
    strcpy(dest->email, sourc->email);
    strcpy(dest->phone, sourc->phone);
}

struct AddressBook *find_address_by_name(struct AddressBook *list, char *name)
{
    struct AddressBook *tmp = list;
    struct AddressBook *result = NULL;
    struct AddressBook *result_tmp = result;
    struct AddressBook *p = NULL;
    while(tmp != NULL){
        if(strcmp(tmp->name, name) == 0){
            if(result == NULL){
                result = (struct AddressBook *)malloc(sizeof(struct AddressBook));
                result_tmp = result;
            }
            p = result_tmp;
            addrbcpy(result_tmp, tmp);
            result_tmp->next = (struct AddressBook *)malloc(sizeof(struct AddressBook));
            result_tmp = result_tmp->next;
        }
        tmp = tmp->next;
    }
    if(result != NULL){
        free(result_tmp);
        if(p != NULL)
            p->next = NULL;
    }
    return result;
}

struct AddressBook * find_address_by_surname(struct AddressBook *list, char *surname)
{
    struct AddressBook *tmp = list;
    struct AddressBook *result = NULL;
    struct AddressBook *result_tmp = result;
    struct AddressBook *p = NULL;
    while(tmp != NULL){
        if(strcmp(tmp->surname, surname) == 0){
            if(result == NULL){
                result = (struct AddressBook *)malloc(sizeof(struct AddressBook));
                result_tmp = result;
            }
            p = result_tmp;
            addrbcpy(result_tmp, tmp);
            result_tmp->next = (struct AddressBook *)malloc(sizeof(struct AddressBook));
            result_tmp = result_tmp->next;
        }
        tmp = tmp->next;
    }
    if(result != NULL){
        free(result_tmp);
        if(p != NULL)
            p->next = NULL;
    }
    return result;
}

struct AddressBook *find_address_by_email(struct AddressBook *list, char *email)
{
    struct AddressBook *tmp = list;
    struct AddressBook *result = NULL;
    struct AddressBook *result_tmp = NULL;
    struct AddressBook *p = NULL;
    while(tmp != NULL){
        if(strcmp(tmp->email, email) == 0){
            if(result == NULL){
                result = (struct AddressBook *)malloc(sizeof(struct AddressBook));
                result_tmp = result;
            }
            p = result_tmp;
            addrbcpy(result_tmp, tmp);
            result_tmp->next = (struct AddressBook *)malloc(sizeof(struct AddressBook));
            result_tmp = result_tmp->next;
        }
        tmp = tmp->next;
    }
    if(result != NULL){
        free(result_tmp);
        if(p != NULL)
            p->next = NULL;
    }
    return result;
}

struct AddressBook *find_address_by_phone (struct AddressBook *list, char *phone)
{
    struct AddressBook *tmp = list;
    struct AddressBook *result = NULL;
    struct AddressBook *result_tmp = result;
    struct AddressBook *p = NULL;
    while(tmp != NULL){
        if(strcmp(tmp->phone, phone) == 0){
            if(result == NULL){
                result = (struct AddressBook *)malloc(sizeof(struct AddressBook));
                result_tmp = result;
            }
            p = result_tmp;
            addrbcpy(result_tmp, tmp);
            result_tmp->next = (struct AddressBook *)malloc(sizeof(struct AddressBook));
            result_tmp = result_tmp->next;
        }
        tmp = tmp->next;
    }
    if(result != NULL){
        free(result_tmp);
        if(p != NULL)
            p->next = NULL;
    }
    return result;
}
