#include <stdio.h>
#include <string.h>
#include "contact.h"
#include "validation.h"

// validation for name
int is_validname(char name[]) 
{
    int flag = 0;

    // Loop through each character in the name
    for (int i = 0; name[i] != '\0'; i++) 
    {
        // check for uppercase, lowercase & space
        if ((name[i] >= 'a' && name[i] <= 'z') ||(name[i] >= 'A' && name[i] <= 'Z') ||(name[i] == ' '))
        {
            flag = 1;   // valid so far
        }
        else 
        {
            flag = 0;   // invalid character found
            printf("\033[31mInvalid name: it should contain only alphabets\033[0m\n");
            break;
        }
    }
    return flag;   // return 1 if valid, 0 otherwise
}

// validation for phone
int is_validphone(char phone[]) 
{
    int flag = 1;

    // Check every character is a digit
    for (int i = 0; phone[i] != '\0'; i++) 
    {
        if (!(phone[i] >= '0' && phone[i] <= '9')) 
        {
            flag = 0; // non-digit found
            break;
        }
    }

    // check length is exactly 10 digits
    if (strlen(phone) != 10) 
    {
        flag = 0;
        printf("\033[31mInvalid phone number: it should be 10 numbers\033[0m\n");
    }
    return flag;   // return 1 if valid
}

// validation for email
int is_validemail(char email[]) 
{
    int flag = 0;

    // email must start with lowercase alphabet
    if (email[0] >= 'a' && email[0] <= 'z')
    {
        // check characters before '@'
        for (int i = 1; email[i] != '\0'; i++) 
        {
            // valid characters before '@'
            if ((email[i] >= 'a' && email[i] <= 'z') ||(email[i] >= '0' && email[i] <= '9') ||(email[i] == '_'))
            {
                flag = 1; // valid so far
            }
            else if (email[i] == '@')
            {
                // check domain must be "@gmail.com"
                if (strcmp(strstr(email + i, "@gmail.com"), "@gmail.com") == 0)
                {
                    return 1; // valid email
                }
                else
                {
                    printf("\033[31mInvalid email: Enter valid email\033[0m\n");
                    return 0;
                }
            }
            else
            {
                // invalid character found
                printf("\033[31mInvalid email: Enter valid email\033[0m\n");
                break;
            }
        }

        // if '@' is missing
        char *ptr = strstr(email, "@");
        if (ptr == NULL)
        {
            flag = 0;
            printf("\033[31mInvalid email\033[0m\n");
        }

        return flag;  // return final result
    }
    else 
    {
        // invalid first character
        printf("\033[31mInvalid email: before @gmail.com atleast one char\033[0m\n");
        return 0;
    }
}
