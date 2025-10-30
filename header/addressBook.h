struct AddressBook {
	char *name;
	char *surname;
	char *email;
	char *number;
	struct AddressBook *next;
};

struct AddressBook *create_node_from_file(const char *line);
struct AddressBook *create_node(char *name, char *surname, char *email, char *phone);
struct AddressBook *create_node_at_index(char *name, char *surname, char *email, char *phone, const int index);
struct AddressBook *find_address_by_index(const int index);
struct AddressBook *find_address_by_name(char *name);
struct AddressBook *find_address_by_surname(char *surname);
struct AddressBook *find_address_by_email(char *email);
struct AddressBook *find_address_by_phone(char *phone);
int delete_all_addresses(struct AddressBook **list);
int delete_address_at_index(struct AddressBook **list);
void load_addresses(const FILE *file, struct AddressBook **list);
void print_all_addresses(struct AddressBook *list);
