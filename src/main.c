#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "addressBook.h"

void hanndle_node_add(struct AddressBook **list, int *count);
void searching_node(struct AddressBook *list, const int count);
void search_by_text(struct AddressBook *list);
void deleting_nodes(struct AddressBook **list, int *count);

int main(void)
{
    struct AddressBook *list = NULL;
    int count = 0;

    char *file = NULL;
    char *file_name = "/addresses.csv";
    file = (char *)malloc(strlen(getenv("HOME")) + strlen(file_name) + 1);
    strcpy(file, getenv("HOME"));
    strcat(file, file_name);
    FILE *address_file = NULL;
    address_file = fopen(file, "r");

    if (address_file != NULL) {
	load_addresses(&address_file, &list, &count);
	fclose(address_file);
    }

    while (1) {
        printf("What would you like to do: (A)dd to list, (P)rint list, (F)ind in list, (D)elete from list, or (Q)uit: ");
        char input;
        input = fgetc(stdin);
        while(fgetc(stdin) != '\n');

        switch (input) {
            case 'A':
            case 'a':
                hanndle_node_add(&list, &count);
                break;
            case 'P':
            case 'p':
                if(count == 0){
                    printf("Address book is empty\n");
                    break;
                }
                print_all_addresses(list);
                break;
            case 'F':
            case 'f':
                searching_node(list, count);
                break;
            case 'D':
            case 'd':
                deleting_nodes(&list, &count);
                break;
            case 'Q':
            case 'q':
                printf("Closing program\n");
                delete_all_addresses(&list, &count);
                return 0;
            default:
                printf("Please input a valid option\n");
                break;
        }
    }

    return 0;
}

void deleting_nodes(struct AddressBook **list, int *count)
{
    printf("Delete (A)ll entries or at (I)ndex: ");
    char input;
    input = fgetc(stdin);
    while(fgetc(stdin) != '\n');

    switch(input) {
        case 'A':
        case 'a':
            delete_all_addresses(list, count);
            printf("Deleted all entries\n");
            break;
        case 'I':
        case 'i':
            printf("Write an index where to add entry: ");

            int num = -1;
            scanf("%d", &num);
            while(fgetc(stdin) != '\n');

            if (num < 0) {
                printf("Incorect number format\n");
                break;
            }
            if (num > *count) {
               printf("Index larger than the address book\n");
               break;
            }
            
            delete_address_at_index(list, num, count);
            printf("Deleted entry\n");
            break;
        default:
            printf("Invalid input\n");
            break;
    }
}

void hanndle_node_add(struct AddressBook **list, int *count)
{
	char *ptr = NULL;
	char name[20];
	printf("Write a name: ");
	fgets(name, 19, stdin);
	if (!(ptr = strchr(name, '\n'))) {
	    name[strlen(name) - 1] = '\0';
	    while(fgetc(stdin) != '\n');
	} else {
		*ptr = '\0';
	}

	char surname[30];
	printf("Write a surname: ");
	fgets(surname, 29, stdin);
	if (!(ptr = strchr(surname, '\n'))) {
	    surname[strlen(surname) - 1] = '\0';
	    while(fgetc(stdin) != '\n');
	} else {
		*ptr = '\0';
	}

	char email[50];
	printf("Write a email: ");
	fgets(email, 49, stdin);
	if (!(ptr = strchr(email, '\n'))) {
	    email[strlen(email) - 1] = '\0';
	    while(fgetc(stdin) != '\n');
	} else {
		*ptr = '\0';
	}

	char phone[20];
	printf("Write a phone: ");
	fgets(phone, 19, stdin);
	if (!(ptr = strchr(phone, '\n'))) {
	    phone[strlen(phone) - 1] = '\n';
	    while(fgetc(stdin) != '\n');
	}

	struct AddressBook *node = create_node(name, surname, email, phone);
	if(node == NULL){
	    perror("Failed to add entry to address book");
	    return;
	}
	printf("Add the address to the (E)nd or at an (I)ndex?: ");
	char pos = fgetc(stdin);
	fgetc(stdin);
	switch(pos){
	    case'E':
	    case'e':
            add_node(list, node, count);
            printf("Node added\n");
            break;
	    case 'I':
	    case 'i':
            printf("Write an index where to add entry: ");

            int num = -1;
            scanf("%d", &num);
            while(fgetc(stdin) != '\n');

            if (num < 0) {
                printf("Incorect number format\n");
                break;
            }
            if (num > *count) {
               printf("Index larger than the address book\n");
               break;
            }

            add_node_at_index(list, node, num, count);
            printf("Node added\n");
		break;
	    default:
            printf("Invalid input\n");
            break;
	}

}

void searching_node(struct AddressBook *list, const int count)
{
    printf("Search by (T)ext/(I)ndex: ");
    char input = fgetc(stdin);
    while(fgetc(stdin) != '\n');
    switch(input){
        case 'I':
        case 'i':
            printf("Entry index: ");
            int num = -1;
            scanf("%d", &num);
            while(fgetc(stdin) != '\n');

            if (num < 0) {
                printf("Incorect number format\n");
                break;
            }
            if (num > count) {
               printf("Index larger than the address book\n");
               break;
            }
            struct AddressBook *person = find_address_by_index(list, num);
            if (person == NULL) {
                printf("Failed to get entry\n");
            } else {
                print_address(person, num);
            }
            break;
        case 'T':
        case 't':
            search_by_text(list);
            break;
        default:
            printf("Invalid input\n");
            break;
    }
}

void search_by_text(struct AddressBook *list)
{
    char par[50];
    char *ptr = NULL;
    printf("Search text: ");
    fgets(par, 49, stdin);
    if (!(ptr = strchr(par, '\n'))) {
        par[strlen(par) - 1] = '\0';
        while(fgetc(stdin) != '\n');
    } else {
        *ptr = '\0';
    }
    printf("Search by (N)ame, (S)urname, (E)mail, (P)hone: ");
    char input = fgetc(stdin);
    while(fgetc(stdin) != '\n');
    struct AddressBook *person = NULL;
    switch(input) {
        case 'N':
        case 'n':
            person = find_address_by_name(list, par);
            break;
        case 'S':
        case 's':
            person = find_address_by_surname(list, par);
            break;
        case 'E':
        case 'e':
            person = find_address_by_email(list, par);
            break;
        case 'P':
        case 'p':
            person = find_address_by_phone(list, par);
            break;
        default:
            printf("Invalid input\n");
            break;
    }
    if (person == NULL) {
        printf("Failed to find a match\n");
        return;
    } else {
        print_all_addresses(person);
    }
}
