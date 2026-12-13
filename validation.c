#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"

// Validate phone number
int validate_phone(AddressBook *addressBook, char *phone)
{
    int flag = 0;

    // Check whether phone number contains exactly 10 characters
    if(strlen(phone) != 10)
    {
        return 0;
    }

    // Check whether all characters are digits
    for(int i = 0; phone[i] != '\0'; i++)
    {
        if(isdigit((unsigned char)phone[i]))
        {
            flag++;
        }
    }

    if(flag != 10)
    {
        printf("Please enter only digits!\n");
        return 0;
    }

    // Check for duplicate phone numbers
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].phone, phone) == 0)
        {
            printf("Number is already registered!\n");
            return 0;
        }
    }

    return 1;
}


// Validate email
int validate_email(AddressBook *addressBook, char *email)
{
    int found_at_the_rate = 0;
    int found_dot = 0;

    if(email[0] == '@' || email[0] == '.')
    {
        return 0;
    }

    for(int i = 0; email[i] != '\0'; i++)
    {
        if(isupper((unsigned char)email[i]))
        {
            return 0;
        }

        if(email[i] == '@')
        {
            found_at_the_rate++;

            if(email[i + 1] == '.' || email[i + 1] == '\0')
            {
                return 0;
            }

            for(int j = i + 2; email[j] != '\0'; j++)
            {
                if(email[j] == '.')
                {
                    found_dot++;

                    if(email[j + 1] == '\0')
                    {
                        return 0;
                    }

                    for(int k = j + 1; email[k] != '\0'; k++)
                    {
                        if(!isalnum((unsigned char)email[k]))
                        {
                            return 0;
                        }
                    }
                }
            }
        }
    }

    // Exactly one @ and one dot are required by this validation approach
    if(found_at_the_rate != 1 || found_dot != 1)
    {
        return 0;
    }

    // Check for duplicate email
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].email, email) == 0)
        {
            printf("Email already registered!\n");
            return 0;
        }
    }

    return 1;
}
