#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "validation.h"
//declear variables
char name[56];
char phone[10];
char email[40];

//create the contact
void createContact(AddressBook *addressBook) 
{
    int res;

    // ===== READ NAME (DUPLICATE NAME ALLOWED) =====
    do {
        printf("\033[35mEnter name : \033[0m");
        scanf("%s", name);   // read 
        // Validate name format
        res = is_validname(name);
    } while (res == 0);

    // ===== READ PHONE NUMBER (MUST BE UNIQUE) =====
    do {
        printf("\033[35mEnter number : \033[0m");
        scanf("%s", phone);
        res = is_validphone(phone); // validate format
        if (res == 1) 
        {
            // Check duplicate phone number
            for (int i = 0; i < addressBook->contactCount; i++) 
            {
                if (strcmp(addressBook->contacts[i].phone, phone) == 0) 
                {
                    printf("\033[31mPhone number already exists. Please enter a different number.\033[0m\n");
                    res = 0;   // re-entry phone number
                }
            }
        }
    } while (res == 0);

    // ===== READ EMAIL (MUST BE UNIQUE) =====
    do {
        printf("\033[35mEnter email : \033[0m");
        scanf("%s", email);
        res = is_validemail(email);
        if (res == 1) 
        {
            // Check duplicate email
            for (int i = 0; i < addressBook->contactCount; i++) 
            {
                if (strcmp(addressBook->contacts[i].email, email) == 0) 
                {
                    printf("\033[31mEmail ID already exists. Please enter a different email ID.\033[0m\n");
                    res = 0;   // re-entry email
                }
            }
        }
    } while (res == 0);

    // ===== SAVE TO STRUCTURE =====
    strcpy(addressBook->contacts[addressBook->contactCount].name, name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email, email);
    addressBook->contactCount++;  // add new contact
    printf("\033[32m*****Contact added successfully!!*****\033[0m\n");
}
//search contacts
void searchContact(AddressBook *addressBook) 
{
    char name[100];                     
    char phone[50];                     
    char email[50];                     
    int option;             // Variable to store search option

    do
    {
        // Display search menu option
        printf("\033[33m----------- Search Contact Menu----------\033[0m\n");
        printf("\033[34m1. Search by Name\n");      
        printf("2. Search by Phone Number\n");  
        printf("3. Search by Email\n"); 
        printf("4. Exit Search\033[0m\n");        
        printf("\033[35mEnter your choice: \033[0m");      
        scanf("%d", &option);               
        getchar(); // Consume newline
        if(option == 4) // Exit
        {       
            break;                                 
        }   
        int match[100];         // Array to store matching indexes
        int count = 0;          // Count of matches
        // Switch case for search option
        switch(option)                      
        {
            case 1: // Search by name
                printf("\033[35mEnter name to search: \033[0m");  
                scanf(" %[^\n]", name);      
                getchar();                  
                for(int i = 0; i < addressBook->contactCount; i++) 
                {
                    if(strcmp(addressBook->contacts[i].name, name) == 0)  
                        match[count++] = i; // Store matching index
                }
                break;   
            case 2: // Search by phone number
                printf("\033[35mEnter phone number to search:\033[0m "); 
                scanf(" %[^\n]", phone);     
                getchar();                 
                for(int i = 0; i < addressBook->contactCount; i++) 
                {
                    if(strcmp(addressBook->contacts[i].phone, phone) == 0) 
                        match[count++] = i; // Store matching index
                }
                break;                      
            case 3: // Search by email
                printf("\033[35mEnter email to search: \033[0m"); 
                scanf(" %[^\n]", email);                      
                for(int i = 0; i < addressBook->contactCount; i++)
                {
                    if(strcmp(addressBook->contacts[i].email, email) == 0) 
                        match[count++] = i; // Store matching index
                }
                break;                      
            default:                        
                printf("\033[0;31mInvalid option!\n\033[0m"); 
                continue; // Restart menu                      
        }
        // If no contact found
        if(count == 0)
        {
            printf("\033[0;31mContact not found!\n\033[0m"); 
            continue;
        }
        // If only one match, display it
        if(count == 1)
        {
            int i = match[0]; // Get index
            printf("\n\033[035mContact Found:\n\033[0m");           
            printf("Name : %s\n", addressBook->contacts[i].name);   
            printf("Phone: %s\n", addressBook->contacts[i].phone);  
            printf("Email: %s\n", addressBook->contacts[i].email); 
            printf("-----------------------------\n");  
            continue;
        }
        // Multiple matches
        printf("\n\033[35mMultiple contacts found:\033[0m\n");
        for(int i = 0; i < count; i++)          
        {
            int idx = match[i];                
            printf("%d. Name : %s\n", i + 1, addressBook->contacts[idx].name); 
            printf("   Phone: %s\n", addressBook->contacts[idx].phone);        
            printf("   Email: %s\n", addressBook->contacts[idx].email);         
            printf("-----------------------------\n"); 
        }
        // Ask user to select one
        int select; // Variable to store user's selection
        printf("\033[35mEnter the number of the contact you want to select (1-%d): \033[0m", count);
        scanf("%d", &select);
        getchar(); 
        if(select < 1 || select > count) 
        {
            printf("\033[0;31mInvalid selection!\n\033[0m"); // Invalid choice
            continue; 
        }
        int i = match[select - 1]; // Get index of selected contact
        // Print selected contact details
        printf("\n\033[0;32mSelected Contact:\n\033[0m");
        printf("Name : %s\n", addressBook->contacts[i].name);   // Name
        printf("Phone: %s\n", addressBook->contacts[i].phone);  // Phone
        printf("Email: %s\n", addressBook->contacts[i].email);  // Email
        printf("-----------------------------\n"); 
    } while(1); // Repeat until user chooses to exit
}

// Edit contact
void editContact(AddressBook *addressBook) {
    if (addressBook->contactCount == 0) {
        printf("\033[31mNo contacts available to edit.\033[0m\n");
        return;
    }
    int choice;
    char input[56];
    const char *edit[] = {"name", "phone", "email"};
    do {
        printf("\033[33m----------- Edit Contact Menu----------\033[0m\n");
        printf("\033[34m1. Edit by Name\n");
        printf("2. Edit by Phone Number\n");
        printf("3. Edit by Email\n");
        printf("4. Exit Edit\033[0m\n");
        printf("\033[35mEnter your choice: \033[0m");
        if (scanf("%d", &choice) != 1 || choice < 1 || choice > 4) {
            printf("\033[31mInvalid choice.\033[0m\n");
            while (getchar() != '\n'); // Clear input buffer
            continue;
        }
        if (choice == 4) 
        break; // Exit
        // Ask for search key
        printf("\033[35mEnter %s to search: \033[0m", edit[choice-1]);
        if (scanf("%55s", input) != 1) 
        {
            printf("\033[31mInvalid input.\033[0m\n");
            continue;
        }
        // Find matches
        int match[100], count = 0;
        for (int i = 0; i < addressBook->contactCount; i++) 
        {
            switch(choice) {
                case 1: 
                if (strcmp(addressBook->contacts[i].name, input) == 0) 
                match[count++] = i; 
            break;
                case 2: 
                if (strcmp(addressBook->contacts[i].phone, input) == 0) 
                match[count++] = i; 
            break;
                case 3: 
                if (strcmp(addressBook->contacts[i].email, input) == 0) 
                match[count++] = i; 
            break;
            }
        }
        if (count == 0) 
        {
            printf("\033[31mNo contacts found.\033[0m\n");
            continue;
        }
        // Select contact if multiple matches
        int idx = match[0];
        if (count > 1) 
        {
            printf("\033[35mMultiple contacts found:\033[0m\n");
            for (int i = 0; i < count; i++) 
            {
                int j = match[i];
                printf("%d. %s %s %s\n", i+1, addressBook->contacts[j].name, addressBook->contacts[j].phone, addressBook->contacts[j].email);
            }
            int sel;
            printf("\033[35mSelect contact to edit: \033[0m");
            if (scanf("%d", &sel) != 1 || sel < 1 || sel > count) 
            {
                printf("\033[31mInvalid selection.\033[0m\n");
                continue;
            }
            idx = match[sel-1];
        }
        // Edit selected contact
        switch(choice) {
            case 1: // Name
                printf("\033[35mEnter new %s: \033[0m", edit[choice-1]);
                if (scanf("%55s", input) != 1) {
                    printf("\033[31mInvalid input.\033[0m\n");
                    continue;
                }
                strcpy(addressBook->contacts[idx].name, input);
                break;
            case 2: // Phone
                while (1) {
                    printf("\033[35mEnter new %s: \033[0m", edit[choice-1]);
                    if (scanf("%55s", input) != 1) 
                    {
                        printf("\033[31mInvalid input.\033[0m\n");
                        continue;
                    }
                    if (!is_validphone(input)) 
                    {
                        printf("\033[31mInvalid phone. Re-enter.\033[0m\n");
                        continue;
                    }
                    int duplicate = 0;
                    for (int i = 0; i < addressBook->contactCount; i++)
                        if (i != idx && strcmp(addressBook->contacts[i].phone, input) == 0) 
                        duplicate = 1;
                    if (duplicate) 
                    {
                        printf("\033[31mPhone already exists. Re-enter.\033[0m\n");
                        continue;
                    }
                    strcpy(addressBook->contacts[idx].phone, input);
                    break;
                }
                break;
            case 3: // Email
                while (1) {
                    printf("\033[35mEnter new %s: \033[0m", edit[choice-1]);
                    if (scanf("%55s", input) != 1) 
                    {
                        printf("\033[31mInvalid input.\033[0m\n");
                        continue;
                    }
                    if (!is_validemail(input)) 
                    {
                        printf("\033[31mInvalid email. Re-enter.\033[0m\n");
                        continue;
                    }
                    int duplicate = 0;
                    for (int i = 0; i < addressBook->contactCount; i++)
                        if (i != idx && strcmp(addressBook->contacts[i].email, input) == 0) 
                        duplicate = 1;
                    if (duplicate) 
                    {
                        printf("\033[31mEmail already exists. Re-enter.\033[0m\n");
                        continue;
                    }
                    strcpy(addressBook->contacts[idx].email, input);
                    break;
                }
                break;
        }
        printf("\033[32m*****Contact updated successfully!!*****\033[0m\n");
    } while(1);
}

//delete contact
void deleteContact(AddressBook *addressBook) 
{
    int choice = 0;
    char del[50];
    int found = 0;
    // delete menu loop
    do {
        printf("\033[33m\n------Delete by-------\033[0m\n");
        printf("\033[34m1. Name\n");
        printf("2. Phone number\n");
        printf("3. Email ID\n");
        printf("4. Exit\n\033[0m");
        printf("\033[35mEnter your choice: \033[0m");
        scanf("%d", &choice);
        // exit delete section
        if (choice == 4) 
        {
            break;
        }
        // ask for input key
        printf("\033[35mEnter : \033[0m");
        scanf("%s", del);
        found = 0;
        int count = 0;
        int match[100]; // store indices of matches
        // search for matching contacts
        for (int i = 0; i < addressBook->contactCount; i++) 
        {
            switch (choice) {
                case 1:  // match by name
                    if (strcmp(addressBook->contacts[i].name, del) == 0) 
                    {
                        match[count++] = i;
                        found = 1;
                    }
                    break;
                case 2:  // match by phone
                    if (strcmp(addressBook->contacts[i].phone, del) == 0) 
                    {
                        match[count++] = i;
                        found = 1;
                    }
                    break;
                case 3:  // match by email
                    if (strcmp(addressBook->contacts[i].email, del) == 0) 
                    {
                        match[count++] = i;
                        found = 1;
                    }
                    break;
            }
        }
        // Invalid menu choice check
        if (!choice)
        printf("\033[31mInvalid choice. Please try again.\033[0m\n");
        // if matching contact found
        if (found) 
        {
            int idx;
            // multiple matches → ask user to select
            if (count > 1) 
            {
                printf("\033[35mMultiple contacts found:\033[0m\n");
                for (int i = 0; i < count; i++) 
                {
                    int k = match[i];
                    printf("%d. %s  %s  %s\n",i + 1,addressBook->contacts[k].name,addressBook->contacts[k].phone,addressBook->contacts[k].email);
                }
                int select;
                printf("\033[35mEnter selection: \033[0m");
                scanf("%d", &select);
                if (select < 1 || select > count) {
                    printf("\033[31mDelete cancelled.\033[0m\n");
                    continue; // back to menu
                }
                idx = match[select - 1];
            }
            else  // only 1 match
            {
                idx = match[0];
            }
            // shift all contacts left
            for (int i = idx; i < addressBook->contactCount - 1; i++) 
            {
                addressBook->contacts[i] = addressBook->contacts[i + 1];
            }
            addressBook->contactCount--;
            printf("\033[32m*****Contact deleted successfully!!*****\033[0m\n");
        }
        else 
        {
            printf("\033[31mContact not found.\033[0m\n");
        }

    } while (1);
}

//list the contact
void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    // Check if address book is empty
    if(addressBook->contactCount == 0)
    {
        printf("\033[31mNo contact found....\033[0m\n");
        return; // Exit function if no contacts
    }
    else
    {
        // Header for contact list
        printf("\nContact List:\n");
        const char *strline = "-------------------------------------------------------------------------------------";
        printf("%s\n", strline);
        // Table column headings
        printf("| %8s |%20s |%21s |%25s  |\n", "SL.NO", "NAME", "NUMBER", "EMAIL");
        printf("%s\n", strline);
        // Loop through all contacts and print details
        for (int i = 0; i < addressBook->contactCount; i++) 
        {
            printf("| %8d |", i + 1);  // Serial number
            printf("%20s | %20s | %25s |\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            // Separator line after each contact entry
            printf("%s\n", strline);
        }
    }
}

// Save contacts and exit program
void saveAndExit(AddressBook *addressBook) 
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS);              // Exit the program
}

// Initialize the address book
void initialize(AddressBook *addressBook) 
{
    addressBook->contactCount = 0;   // Start with zero contacts
    // Load contacts stored in the file into the addressBook structure
    loadContactsFromFile(addressBook);
}
