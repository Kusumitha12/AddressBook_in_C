#include <stdio.h>
#include "file.h"

// Save contacts to file
void saveContactsToFile(AddressBook *addressBook) 
{
    // Open file in write mode
    FILE *file = fopen("contacts.txt", "w");

    // Check if file opening failed
    if (file == NULL) 
    {
        printf("\033[31mError opening file.\033[0m\n");
        return;
    }

    // Save number of contacts first
    fprintf(file, "%d\n", addressBook->contactCount);

    // Save each contact to file
    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        // Format: name,phone,email
        fprintf(file, "%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    fclose(file); // Close file
    printf("\033[32mContacts saved successfully.\033[0m\n");
}

// Load contacts from file
void loadContactsFromFile(AddressBook *addressBook) 
{
    // Open file in read mode
    FILE *file = fopen("contacts.txt", "r");

    // If file does not exist → start with empty address book
    if (file == NULL) 
    {
        addressBook->contactCount = 0;
        return;
    }

    // Read number of contacts stored in file
    fscanf(file, "%d\n", &addressBook->contactCount);

    // Read each contact (format: name,phone,email)
    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        fscanf(file, "%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    fclose(file); // Close file after loading
}
