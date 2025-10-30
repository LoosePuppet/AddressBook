#include <stdio.h>
#include "addressBook.h"

int main(void)
{
    struct AddressBook *list = NULL;
    int count = 0;
    char file_name[] = "addresses.csv";
    FILE *address_file = NULL;
    address_file = fopen(file_name, "r");
    if(address_file != NULL){
    }
    return 0;
}
