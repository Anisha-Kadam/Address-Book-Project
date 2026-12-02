/*
  Name: Anisha Anil Kadam
  Student id: 26018_076
  Start Date: 31st Aug 2026
  End Date: 6th Sep 2026
                           */
#include <stdio.h>
#include "contact.h"

int main() {
    int choice;
    AddressBook addressBook; // structure var
    initialize(&addressBook); // Initialize the address book
    printf("\n====================================================\n");
    printf("\t\tADDRESS BOOK\n");
    printf("\t   Contact Mangmenent System\n");
    printf("====================================================\n");
    

    do {
        printf("\n+---------------------------------------------------+\n");
          printf("|                 ADDRESS BOOK MENU                 |\n");
          printf("+---------------------------------------------------+\n");
          printf("Total Contacts: %d\n\n",addressBook.contactCount);
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save contacts\n");		
        printf("7. Exit\n");
        printf("-----------------------------------------------------\n");
        printf("Enter your choice: ");

        int ret = scanf("%d", &choice);
        if(ret!=1)
        {
        while(getchar() != '\n');
        printf("Invalid choice. Please try again.\n");
        continue;
        }
        
        switch (choice) {
            case 1:
                createContact(&addressBook);  
                break;
            case 2:     
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4: 
                deleteContact(&addressBook);
                break;
            case 5:
                listContacts(&addressBook); 
                break;
            case 6:
                printf("Contacts saved successfully.\nReturning to menu...\n");
                saveContactsToFile(&addressBook);
                break;
            case 7:
            printf("Exiting from Address Book Menu...\n");
            //exit from function
            break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice!=7);
    
       return 0;
}
