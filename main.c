/*
Name    : Kusumitha A
Date    : 23/11/2025
Project : Address Book
Language: C

*******Address Book Management System*******

Overview

The system provides the following features:
- Create new contacts
- Search for existing contacts
- Edit contacts
- Delete contacts
- List all contacts
- Save contacts to a file
- Load contacts from a file

Code Structure
- contact.h: Structure definition & function prototypes
- file.h: File operations (save/load)
- validation.h: Input validation
- main.c: Menu-driven main program
- contact.c: Create, search, edit, delete functions
- file.c: Save & load functions
- validation.c: Validation logic

*/

#include <stdio.h>
#include "contact.h"

int main() 
{
    int choice;        // User menu choice
    int sortChoice;    // Sorting (not used currently)
    AddressBook addressBook;

    initialize(&addressBook); // Load contacts from file into memory

    // Menu loop - runs until user selects Exit (7)
    do {
        // Display main menu
        printf("\033[34m\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Save contacts\n");
        printf("7. Exit\n\033[0m");

        // Ask user for choice
        printf("\033[35mEnter your choice: \033[0m");
        scanf("%d", &choice);

        // Perform action based on choice
        switch (choice) 
        {
            case 1:
                // Add a new contact
                createContact(&addressBook);
                break;

            case 2:
                // Search by name / phone / email
                searchContact(&addressBook);
                break;

            case 3:
                // Modify existing contact
                editContact(&addressBook);
                break;

            case 4:
                // Delete selected contact
                deleteContact(&addressBook);
                break;

            case 5:
                // Show all contacts in formatted table
                listContacts(&addressBook, sortChoice);
                break;

            case 6:
                // Save contacts to file
                printf("\033[32mSaving contacts...\033[0m\n");
                saveContactsToFile(&addressBook);
                break;

            case 7:
                // Exit message
                printf("........EXIT.......\n");
                break;

            default:
                // If input is not 1-7
                printf("\033[31mInvalid choice. Please try again.\033[0m\n");
                break;  
        }

    } while (choice != 7); // Repeat menu until user exits

    return 0;
}
