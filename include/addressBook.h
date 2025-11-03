#ifndef ADDRESS_H
#define ADDRESS_H

struct AddressBook {
	char name[20];
	char surname[30];
	char email[50];
	char phone[20];
	struct AddressBook *next;
};

///functions for creating new nodes in the address book
//Used when reading data from a file
struct AddressBook *create_node_from_file(char *line);
//Used with data from file and user input
struct AddressBook *create_node(char *name, char *surname, char *email, char *phone);
///Functions to find a specif address entry
struct AddressBook *find_address_by_index(struct AddressBook *list, const int index);
struct AddressBook *find_address_by_name(struct AddressBook *list, char *name);
struct AddressBook *find_address_by_surname(struct AddressBook *list, char *surname);
struct AddressBook *find_address_by_email(struct AddressBook *list, char *email);
struct AddressBook *find_address_by_phone(struct AddressBook *list, char *phone);

void add_node(struct AddressBook **list, struct AddressBook *node, int *count);
void add_node_at_index(struct AddressBook **list, struct AddressBook *node, const int index, int *count);
void delete_all_addresses(struct AddressBook **list, int *count);
void delete_address_at_index(struct AddressBook **list, const int index, int *count);
void load_addresses(FILE **file, struct AddressBook **list, int *count);
void print_all_addresses(struct AddressBook *list);
//Usually used to print the result of the find_address functions
void print_address(struct AddressBook *address, const int index);

#endif
