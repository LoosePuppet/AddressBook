#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <signal.h>
#include "addressBook.h"
#include "eventHandle.h"

volatile sig_atomic_t run = 1;

void sig_handler(int signum)
{
    printf("\nSignal caught\n");
    fprintf(stdin, "ppp0\n");
    run = 0;
}

int main(void)
{
    signal(SIGINT, sig_handler);
    signal(SIGTERM, sig_handler);
    signal(SIGSTOP, sig_handler);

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
    free(file);

    while (run) {
        printf("What would you like to do: (A)dd to list, (P)rint list, (F)ind in list, (D)elete from list, or (Q)uit: ");
        char input;
        input = fgetc(stdin);
        printf("%c\n", input);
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
                delete_all_addresses(&list);
                return 0;
            default:
                printf("Please input a valid option\n");
                break;
        }
    }
    printf("Closing program\n");
    delete_all_addresses(&list);

    return 0;
}
