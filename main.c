/*
    NAME: BALAJI M
    BATCH_ID : 26023f_010
    DATE: 04/10/2026
    DESCRIPTION: Address Book - THE MENU DRIVEN APPLICATION DEVELOPED USING C PROGRAMMING LANGUAGE TO
                 MANAGE CONTACT INFORMATION


    SAMPLE INPUT 1: 
        Address Book Menu:               
        1. Create contact
        2. Search contact
        3. Edit contact
        4. Delete contact
        5. List all contacts
        6. Save contacts
        7. Exit
        Enter your choice: 5


        1. Sort by name
        2. Sort by phone
        3. Sort by email
        enter the choice to list in order: 1

    SAMPLE OUTPUT 1:

        Index   Name               phone           email
        0       Bala Adhithyavelan      9600467301      velan@gmail.com
        1       balaji  8056069294      balajimac@gmail.com
        2       Kishore 8886667778      kishore@yahoo.com
        3       Monish  7564526378      moni@psvp.in
        4       suriya  7634237896      mictian@gmail.com
        5       Thivakar        7543567891      thiv@gmail.com
    

    SAMPLE INPUT 2:
        Address Book Menu:
        1. Create contact
        2. Search contact
        3. Edit contact
        4. Delete contact
        5. List all contacts
        6. Save contacts
        7. Exit
        Enter your choice: 4

        SEARCH CONTACT BY:
        1.Name
        2.Phone
        3.Email
        Enter the choice: 1
        Enter the Name to search: KIS

    SAMPLE OUTPUT 2:
    2 Name: Kishore
      Phone: 8886667778
      Email: kishore@yahoo.com
      Contact found!

    Enter the S.no to delete: 2
    Do you want to delete it permanently (Y/N): Y
    Contact deleted successfully!
   

*/


#include <stdio.h>
#include "contact.h"

int main() {
    //Declaration of choice and sortchoice
    int choice,sortChoice;
    AddressBook addressBook; // structure declaration
    initialize(&addressBook); // Initialize the address book

    //loop to ask input from user to make actions in addressbook until exit
    do {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save contacts\n");		
        printf("7. Exit\n");

        //prompt user to select option from the choice
        printf("Enter your choice: ");
        scanf("%d", &choice);
        printf("\n");
        
        switch (choice) {
            case 1:
                //call function to create new contact
                createContact(&addressBook);
                break;
            case 2:
                //call function to search contact
                searchContact(&addressBook);
                break;
            case 3:
                //call function to edit existing contact
                editContact(&addressBook);
                break;
            case 4:
                //call function to delete contact
                deleteContact(&addressBook);
                break;
            case 5:  
                printf("LIST CONTACTS BY:\n");
                printf("1.Name\n");
                printf("2.Phone\n");
                printf("3.Email\n");

                
                printf("Enter the choice to list in order: ");
                scanf("%d",&sortChoice);
                if (sortChoice <= 0 || sortChoice > 3)
                {
                    printf("Invalid input to sort!\n");
                    break;
                }
                else
                {
                    //call function to list contacts by sorting
                    listContacts(&addressBook, sortChoice);
                    break;
                }
            
            case 6:
                printf("Saving and Exiting...\n");
                //call function to save contact
                saveContactsToFile(&addressBook);
                break;
            default:
                
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);  //exit the loop if user enters invalid input
    
       return 0;
}
