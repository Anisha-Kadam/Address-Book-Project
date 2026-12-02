#include <stdio.h>
#include "file.h"

// Save all contacts from AddressBook structure into contact.csv
void saveContactsToFile(AddressBook *addressBook) {

    // Open the CSV file in write mode
    // "w" creates a new file or overwrites the existing file
    FILE *fp1= fopen("contact.csv","w");

    // Store the total number of contacts as the first line
    fprintf(fp1,"%d\n",addressBook->contactCount);

    // Traverse all contacts and write their details to the file
    for(int i=0;i<addressBook->contactCount;i++)
    {
        // Store name, phone and email separated by commas
        fprintf(fp1,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
 
    // Close the file after writing is completed 
  fclose(fp1);
}

// Load contacts from contact.csv into AddressBook structure
void loadContactsFromFile(AddressBook *addressBook) {
    FILE *fp= fopen("contact.csv","r");
     // Open the CSV file in read mode

      // Check whether the file was opened successfully
    if(fp==NULL)
    { 
        // Display the reason for file-opening failure
        perror(" ");

        // Return to the calling function
        return ;
    }
    
     // Read the total number of contacts stored in the first line
    fscanf(fp,"%d",&addressBook->contactCount);

    // Check whether the address book contains zero contacts
    if(addressBook->contactCount==0)
    {
        printf("Contact list is empty.\n");
        // No contacts to read, so return
        return;
    }

    // Read each contact from the CSV file
    for(int i=0;i<addressBook->contactCount;i++)
    {
        // Read name, phone and email separated by commas
        fscanf(fp," %[^,], %[^,], %[^\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    // Close the file after reading is completed
    fclose(fp);
}
