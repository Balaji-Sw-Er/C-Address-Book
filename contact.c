#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include "validation.h"
                        
void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    // Sort contacts based on the chosen criteria
    	Contact temp; //Temporary structure variable
	printf("\n==========================================================================\n");
	printf("                     ADDRESS BOOK - CONTACT DIRECTORY\n");
	printf("==========================================================================\n");
	printf("%-6s %-22s %-15s %-28s\n", "Index", "Name", "Phone", "Email");
	printf("--------------------------------------------------------------------------\n");
 

    //List the contacts by name if user enters 1
    if(sortCriteria == 1)
    {

    
        for(int i = 0;i < addressBook->contactCount;i++)
        {
            for(int j = i+1;j<addressBook->contactCount;j++)
            {   
                //if greater than 0 first contact swap to next
                if(strcasecmp(addressBook->contacts[i].name,addressBook->contacts[j].name) > 0) 
                {

                    temp = addressBook->contacts[i];
                    addressBook->contacts[i] = addressBook->contacts[j];
                    addressBook->contacts[j] = temp;

                }
            }
        }
        //Prints the sorted contacts by name
        for(int i = 0;i < addressBook->contactCount;i++)
        {
          printf("%-6d %-22s %-15s %-30s\n",i,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email); 
        }
   }

    //List the contacts by Phone number if user enters 2
    if(sortCriteria == 2)
    {
    
        for(int i = 0;i < addressBook->contactCount;i++)
        {
            for(int j = i+1;j<addressBook->contactCount;j++)
            {
                //if greater than 0 first contact swap to next
                if(strcmp(addressBook->contacts[i].phone,addressBook->contacts[j].phone) > 0)
                {
                    temp = addressBook->contacts[i];
                    addressBook->contacts[i] = addressBook->contacts[j];
                    addressBook->contacts[j] = temp;

                }
            }
        }
        //Prints the sorted contacts by phone number
       for(int i = 0;i < addressBook->contactCount;i++)
        {
          printf("%-6d %-22s %-15s %-30s\n",i,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        }
    }

    //List the contacts by email if user enters 3
    if(sortCriteria == 3)
    {

    
        for(int i = 0;i < addressBook->contactCount;i++)
        {

            for(int j = i+1;j<addressBook->contactCount;j++)
            {
                //if greater than 0 first contact swap to next
                if(strcasecmp(addressBook->contacts[i].email,addressBook->contacts[j].email) > 0)
                {
                    temp = addressBook->contacts[i];
                    addressBook->contacts[i] = addressBook->contacts[j];
                    addressBook->contacts[j] = temp;

                }
            }
        }
        //Prints the sorted contacts by email id
        for(int i = 0;i < addressBook->contactCount;i++)
        {
          printf("%-6d %-22s %-15s %-30s\n",i,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        }
    }
  printf("==========================================================================\n");
  printf("Total Contacts: %d\n", addressBook->contactCount);
    
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;

    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{

   char str[100];
   getchar(); //to remove the new line leftover in the input buffer

   //read name from user
    printf("Name: ");
    scanf("%[^\n]",str);
    getchar();  //to remove the new line leftover in the input buffer
    strcpy(addressBook->contacts[addressBook->contactCount].name,str);
   
    //read phone number from user until it is valid
    int ret;
    do
    {
        printf("Phone: ");
        scanf("%s",str);
        getchar();  //to remove the new line leftover in the input buffer
        ret = validate_phone(addressBook,str);
        if(ret == 1)
        {
            //Copy the phone number from source to addressbook 
            strcpy(addressBook->contacts[addressBook->contactCount].phone,str);
        }
        else
        {
            printf("Please enter the valid phone number !\n");
        }

    } while (ret != 1);

    

    //read email from user until it is valid
    int res;
    do
    {
        printf("Email id: ");
        scanf("%s",str);
        getchar(); //to remove the new line leftover in the input buffer
        res = validate_email(addressBook,str);
        if(res == 1)
        {
            //Copy the phone number from source to addressbook 
            strcpy(addressBook->contacts[addressBook->contactCount].email,str);
        }
        else
        {
            printf("Please enter the valid email Id !\n");
        }

        
    } while (res != 1);
    
    
    addressBook->contactCount++;



}

int searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    char name[50];
    char phone[50];
    char email[50];
    printf("SEARCH CONTACT BY:\n");
    printf("1.Name\n");
    printf("2.Phone\n");
    printf("3.Email\n");

    int choice;

    //prompt the user to enter choice to search
    printf("Enter the choice: ");
    scanf("%d",&choice);
    switch (choice)
    {
        case 1:
            getchar();
            printf("Enter the Name to search: " );
            scanf("%[^\n]",name);
            printf("\n");
            break;

        case 2:
            
            printf("Enter the Phone number to search: " );
            scanf("%s",phone);
            printf("\n");
            break;

        case 3:
            
            printf("Enter the Email to search: " );
            scanf("%s",email);
            printf("\n");
            break;
        
        
        default:
            printf("Invalid choice!\n");
            break;
    }

    int flag = 0;
    for(int i = 0;i<addressBook->contactCount;i++)
    {
        //Search by name in addressbook
        if(choice == 1 && strcasestr(addressBook->contacts[i].name,name)!= NULL)
        {
            printf("%d ",i);
            printf("Name: %s\n  Phone: %s\n  Email: %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            printf("Contact found!\n");
            printf("\n");
            flag = 1;
        }

        //Search by phone number in addressbook
        else if(choice == 2 && strcasestr(addressBook->contacts[i].phone,phone)!= NULL )
        {
            printf("%d ",i);
            printf("Name: %s\n  Phone: %s\n  Email: %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            printf("Contact found!\n");
            printf("\n");
            flag = 1;
        }

        //Search by email in addressbook
        else if (choice == 3 && strcasestr(addressBook->contacts[i].email,email)!= NULL)
        {
            printf("%d ",i);
            printf("Name: %s\n  Phone: %s\n  Email: %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            printf("Contact found!\n");
            printf("\n");
            flag = 1;
        }
        
        
    }
    if(flag == 1)
    {
     return 1;
    }
    else
    {
        //Display "contact not found" if addressbook doesn't have the searched contact
        printf("Contact not found!\n");
        return 0;
    }   
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    int ret = searchContact(addressBook); //call search contact to search and edit the required contact
    if(ret == 0)
    {
        printf("Cant't edit !\n");
    }
    else
    {
        int index;
        //get index number of the searched contact to edit
        printf("Enter the S.no to edit: ");
        scanf("%d",&index);
        char str[50];
        int choice;
        printf("1.Edit by name\n");
        printf("2.Edit by phone\n");
        printf("3.Edit by email\n");

        //prompt the usert to enter the choice to edit
        printf("Enter the choice: ");
        scanf("%d",&choice);

        switch (choice)
        {
            case 1:
                //Logic to edit by name
                printf("Enter the name: ");
                scanf(" %[^\n]",str);
                strcpy(addressBook->contacts[index].name,str);
                printf("%d Name: %s\n Phone: %s\n email: %s\n",index,addressBook->contacts[index].name,addressBook->contacts[index].phone,addressBook->contacts[index].email);
                printf("New name changed successfully!\n");
                break;

            case 2:
                //Logic to edit phone number until user enters valid phone number
                int ret;
                do
                {
                    printf("phone: ");
                    scanf("%s",str);
                    getchar();
                    ret = validate_phone(addressBook,str);
                    //chech if validation function returned 1 for success
                    if(ret == 1)
                    {
                        strcpy(addressBook->contacts[index].phone,str);
                    }
                    else
                    {
                        printf("please enter the valid phone number !\n");
                    }

                }while (ret != 1); // repeat loop if phone number validation failed

                //display the updated contact details
                printf("%d Name: %s\n Phone: %s\n email: %s\n",index,addressBook->contacts[index].name,addressBook->contacts[index].phone,addressBook->contacts[index].email);
                printf("New phone number changed successfully!\n");
                break;

            case 3:

                //Logic to edit email until users enters valid email
                int res;
                do
                {
                    
                    printf("email id: ");
                    scanf("%s",str);
                    getchar();
                    res = validate_email(addressBook,str);
                    //chech if validation function returned 1 for success
                    if(res == 1)
                    {
                        strcpy(addressBook->contacts[index].email,str);
                    }
                    else
                    {
                        printf("please enter the valid email Id !\n");
                    }

                    
                } while (res != 1); // repeat loop if email validation failed

                //display the updated contact details
                printf("%d Name: %s\n Phone: %s\n email: %s\n",index,addressBook->contacts[index].name,addressBook->contacts[index].phone,addressBook->contacts[index].email);
                printf("New email id changed successfully!\n");
                break;
        
            default:
                printf("Invalid option!\n");
                break;
        }
    }
    
}

//function to delete contact from addressboook
void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    int ret = searchContact(addressBook); //call search contact to search and delete the required contact
    if(ret == 0)
    {
        //display error message when contact cannot be deleted
        printf("Cant't delete !\n");
    }
    else
    {
        //execute when search is successful and matching index
        int index;
        char permission;
        printf("Enter the S.no to delete: ");
        scanf("%d",&index);

        //prompt user to delete surely or not
        printf("Do you want to delete it permanently (Y/N): ");
        scanf(" %c",&permission);
        if(toupper(permission) == 'Y') 
        {
            for(int i = index;i<addressBook->contactCount;i++)
            {
                //shifts the subsequent contacts by one position
                addressBook->contacts[i] = addressBook->contacts[i+1];
                
            }
            //decrement total count of contacts in addressbook
            addressBook->contactCount--;
            printf("Contact deleted successfully!\n");  //display success message  
        }
        else
        {
            printf("contact not deleted!\n");
        }
    }   
}
