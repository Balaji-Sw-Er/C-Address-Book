#include<stdio.h>
#include "contact.h"
#include<string.h>
#include<ctype.h>

//validate the phone number
int validate_phone(AddressBook* addressBook, char *phone)
{
    int flag = 0;
    int found = 0;

    //check the length of the phone number is equal to 10
    if(strlen(phone) == 10)
    {
        for(int i = 0;i<phone[i]!='\0';i++)
        {
            //check all the 10 characters are digits
            if(isdigit(phone[i])) 
            {
                //count the character digits
                flag++;
            }
        }
        //if count of the character digits is equal to length of phone number (which is 10) , execute the statements
        if(flag == strlen(phone))
        {
            for(int i = 0;i<addressBook->contactCount;i++)
            {
                //compare input string with existing record
                if(strcmp(addressBook->contacts[i].phone,phone) == 0)
                {
                    printf("Number is already registered...!\n");
                    found = 1;
                    return 0;
                }
            }
            //if found == 0, indicate string is found to be valid
            if(found == 0)
            {
                return 1;
            }
        }
        else
        {
            printf("please enter only digits!\n");
            return 0;
        }
    }
}

//validate email
int validate_email(AddressBook* addressBook, char *email)
{
    int found_at_the_rate = 0;
    int found_dot = 0;

   if(email[0] == '@' || email[0] == '.') //'@' and '.' should not be at first
    {
        return 0;
        
    }


    for(int i = 0;email[i]!='\0';i++)
    {
        if(isupper(email[i])) //to check whether the email contains upper case
        {
            return 0;
        }

        if(email[i] == '@')  //to check '@' present before '.' and after some characters
        {
            found_at_the_rate++;  //to check whether the '@' present only once , if contains more than one , it is invalid
           
            if(email[i + 1] == '.') //To check whether the '.' present after '@' , if present it is invalid
            {
                return 0;
            }
            for(int j = i + 2;email[j]!='\0';j++) 
            {

                if(email[j] == '.')
                {
                    found_dot++;  //to check whether the '.' present only once , if contains more than one , it is invalid
                    for(int k = j + 1;email[k]!='\0';k++)
                    {
                        if(!isalnum(email[k]))  //to check the characters are present after the '.'
                        {
                            return 0;
                        }
                    }
                }
            }
        }
        if (strcmp(addressBook->contacts[i].email,email) == 0)
        {
            return 0;
        }
        

    }
    if(found_at_the_rate == 1 && found_dot == 1)
    {
        return 1;
    }
}