#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"


void listContacts(AddressBook *addressBook) 
{
    printf("\n+---------------------------------------------------+\n");
      printf("|                     CONTACTS                      |\n");
      printf("+---------------------------------------------------+\n");

    printf("1. Sort by name\n");
    printf("2. Sort by phone\n");
    printf("3. Sort by email id\n");
    printf("4. Back to Main Menu\n");

    printf("-----------------------------------------------------\n"); 
    printf("Enter the Sort choice: ");

    int Sortchoice;
    int ret=scanf("%d",&Sortchoice);
    // Check whether the user entered a valid integer choice
    if(ret!=1)
    {
        while(getchar() != '\n');
        printf("Invalid choice. Returning to Address Book Menu...\n");
        return;
    }

    switch(Sortchoice)
    {
        case 1: 
            printf("Sorting by name...\n\n");
            // Bubble sort contacts alphabetically according to name
            for(int i=0;i<addressBook->contactCount-1;i++)
            {
                // If current name comes after the next name,
                // swap the complete contact records
                for(int j=0;j<addressBook->contactCount-i-1;j++)
                {
                    if(strcmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name)>0)
                    {
                        Contact temp =addressBook->contacts[j];
                        addressBook->contacts[j]=addressBook->contacts[j+1];
                        addressBook->contacts[j+1]=temp;
                    }
                }
            }

            // Display contacts after sorting 
            printf("-------+-----------------------------+-----------------+--------------------------------+\n");
            printf("%-6s | %-27s | %-15s | %-30s |\n","Sr.No", "Name", "Contact", "Email ID");
            printf("-------+-----------------------------+-----------------+--------------------------------+\n");
            for(int i=0;i<addressBook->contactCount;i++)
            {
                printf("%-6d | %-27s | %-15s | %-30s |\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            }
            printf("-------+-----------------------------+-----------------+--------------------------------+\n");
            break;

        case 2:
            printf("Sorting by phone...\n\n");

            // Bubble sort contacts in ascending order of phone number
            for(int i=0;i<addressBook->contactCount-1;i++)
            {
                // Compare current phone number with the next phone number
                // and swap if current value is greater
                for(int j=0;j<addressBook->contactCount-i-1;j++)
                {
                    if(strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone)>0)
                    {
                        Contact temp= addressBook->contacts[j];
                        addressBook->contacts[j]=addressBook->contacts[j+1];
                        addressBook->contacts[j+1]=temp;
                    }
                }
            }

            // Display contacts after sorting
            printf("-------+-----------------------------+-----------------+--------------------------------+\n");
            printf("%-6s | %-27s | %-15s | %-30s |\n","Sr.No", "Name", "Contact", "Email ID");
            printf("-------+-----------------------------+-----------------+--------------------------------+\n");
            for(int i=0;i<addressBook->contactCount;i++)
            {
                printf("%-6d | %-27s | %-15s | %-30s |\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            }
            printf("-------+-----------------------------+-----------------+--------------------------------+\n");
            break;

        case 3:
            printf("Sorting by email id...\n\n");

            // Bubble sort contacts alphabetically according to email ID
            for(int i=0;i<addressBook->contactCount-1;i++){
                for(int j=0;j<addressBook->contactCount-i-1;j++)
                {
                    // If current email comes after the next email,
                    // swap the complete contact records
                    if(strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email)>0)
                    {
                        Contact temp= addressBook->contacts[j];
                        addressBook->contacts[j]=addressBook->contacts[j+1];
                        addressBook->contacts[j+1]=temp;
                    }
                }
            }

            // Display contacts after sorting
            printf("-------+-----------------------------+-----------------+--------------------------------+\n");
            printf("%-6s | %-27s | %-15s | %-30s |\n","Sr.No", "Name", "Contact", "Email ID");
            printf("-------+-----------------------------+-----------------+--------------------------------+\n");
            for(int i=0;i<addressBook->contactCount;i++)
            {
                printf("%-6d | %-27s | %-15s | %-30s |\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            }
            printf("-------+-----------------------------+-----------------+--------------------------------+\n");
            break;

        case 4:
            // Return to the main Address Book menu
            printf("Returning to Address Book Menu...\n");
            break;

        default:
            // Handle invalid menu choices
            printf("Invalid choice. Returning to Address Book Menu...\n");


    }
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
    printf("\n+---------------------------------------------------+\n");
      printf("|                  CREATE CONTACTS                  |\n");
      printf("+---------------------------------------------------+\n");
    int flag=0;
    int validate=0;

    /* Check whether the address book has reached its maximum capacity */
    if(addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address book is full!\n");
        return;
    }

    //Read name from user and store it in array
    do
    {
        printf("Enter the valid name: ");
        scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].name);
        //Validate the entered name 
        validate= validate_name(addressBook->contacts[addressBook->contactCount].name);

        // If validation fails, ask the user to enter the name again
        if(validate==0)
        printf("Please enter the valid name\n");

    }while(validate!=1);
   

    //Read phone number from user and store it in array
    do
    {
        flag=0;
        validate=0;
        printf("Enter the valid phone: ");
        scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].phone);
        // Check whether the phone number format is valid 
        validate= validate_phone(addressBook->contacts[addressBook->contactCount].phone);

        // Continue duplicate checking only if phone validation is successful
        if(validate)
        {    
            // Assume the phone number is unique initially.
            // If a duplicate is found, flag will be changed to 0.
            flag=1;
            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(strcmp(addressBook->contacts[i].phone,addressBook->contacts[addressBook->contactCount].phone)==0)
                {
                    // Compare the new phone number with every existing contact's phone number.
                    // strcmp() == 0 means both phone numbers are same.
                    printf("Phone number already exists. Please enter a different number.\n");
                    // Duplicate found, so phone number is not acceptable 
                    flag=0;
                    break;
                }
            }
        }
        else
        // Phone number format is invalid 
        printf("Please enter the valid phone\n");

        // Repeat if either:
        // 1. Phone number is invalid, OR
        // 2. Phone number already exists

    }while(validate!=1 || flag!=1);
    

    //Read Email id from user and store it in array
    do
    {
        flag=0;
        validate=0;
        printf("Enter the valid Email id: ");
        scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].email);
        // Check whether the email format is valid
        validate= validate_email(addressBook->contacts[addressBook->contactCount].email);
        // Continue duplicate checking only if email validation is successful
        if(validate)
        {
            // Assume the email is unique initially 
            flag=1;
            for(int i=0;i<addressBook->contactCount;i++)
            {
                // Compare the new email with every existing email.
                // strcmp() == 0 means the email already exists.
                if(strcmp(addressBook->contacts[i].email,addressBook->contacts[addressBook->contactCount].email)==0)
                {
                    printf("Email ID already exists. Please enter a different email ID.\n");
                    // Duplicate found
                    flag=0;
                    break;
                }
            }
        }
        else
            //Email format is invalid
            printf("Please enter the valid email\n");

            // Repeat if either:
            // 1. Email is invalid, OR
            // 2. Email already exists

    }while(validate!=1 || flag!=1);
    // All three fields are valid and unique
    printf("\nContact created successfully.\n");
    printf("To save changes, Select \"Save Contacts\" from the Address Book Menu.\n");

    // Increase contact count after successfully creating the contact
    addressBook->contactCount++;        //Increment Countact Count by one

}

void searchContact(AddressBook *addressBook) 
{
    printf("\n+---------------------------------------------------+\n");
      printf("|                  SEARCH CONTACTS                  |\n");
      printf("+---------------------------------------------------+\n");

    printf("1. Search by name\n");
    printf("2. Search by phone\n");
    printf("3. Search by emaild id\n");
    printf("4. Back to Main Menu\n");

    printf("-----------------------------------------------------\n");
    printf("Enter the search choice: ");

    int searchChoice;
    // Check whether the user entered a valid integer choice
    int ret=scanf("%d",&searchChoice);
    if(ret!=1)
    {
        // Clear the invalid input from the input buffer
        while(getchar() != '\n');
        printf("Invalid choice. Returning to Address Book Menu...\n");
        return;
    }
    int found=0;
    switch(searchChoice)
    {
        case 1:
            // Call searchName() and store the search result
            printf("\nSearching contact by name...\n");
            found=searchName(addressBook);
            // If no contact is found, searchName() returns -1
            if(found==-1)
            printf("No matching contact found.\n\n");

            break;

        case 2:
            printf("\nSearching conatct by phone...\n");
            // Call searchPhone() and store the search result
            found=searchPhone(addressBook);

            // If no contact is found, searchPhone() returns -1
            if(found==-1)
            printf("No matching contact found.\n\n");

            break;

        case 3:
            printf("\nSearching contact by email id...\n");
            // Call searchEmail() and store the search result 
            found=searchEmail(addressBook);
            // If no contact is found, searchEmail() returns -1
            if(found==-1)
            printf("No matching contact found.\n\n");

            break; 
        case 4:
            // Return to the Address Book Main Menu
            printf("Returning to Address Book Menu...\n");
            break;

         default:
            // Handle any choice other than 1 to 4
            printf("Invalid search choice. Returning to Address Book Menu...\n");  
    }
}

void editContact(AddressBook *addressBook)
{
      printf("\n+---------------------------------------------------+\n");
        printf("|                  EDIT CONTACTS                    |\n");
        printf("+---------------------------------------------------+\n");

    printf("1. Edit Name\n");
    printf("2. Edit Phone\n");
    printf("3. Edit Email\n");
    printf("4. Back to Main Menu\n");

    printf("-----------------------------------------------------\n"); 
    printf("Enter the Edit choice: ");

    int edit_option;
    int ret=scanf("%d",&edit_option);
    // Check whether the user entered a valid integer choice 
    if(ret!=1)
    {
        // Clear invalid input from input buffer
        while(getchar() != '\n');
        printf("Invalid choice. Returning to Address Book Menu...\n");
        return;
    }

    int found=-1;
    int flag=1;
    int validate=0;
    switch(edit_option)
    {
        case 1:
            printf("\nEditing contact by name...\n");
            // Search contacts using the existing name 
            found=searchName(addressBook);
            // If no contact is found, stop editing
            if(found==-1)
            {
                printf("No matching contact found.\n");
                break;
            }
        
                printf("\nEnter the index of the contact you want to edit:  ");
                scanf("%d",&found);
                // Index must be greater than zero
                if(found<=0)
                {
                    printf("Entered index is not valid!!\n");
                    break;
                }
           
            do
            {
                
                printf("Enter new valid name: ");
                scanf(" %[^\n]",addressBook->contacts[found-1].name);
                // Validate the newly entered name
                validate=validate_name(addressBook->contacts[found-1].name);

                if(validate==0)
                    // Repeat if name is invalid 
                    printf("Please enter the valid name\n");
                else
                {
                    printf("\nContact updated successfully\n"); 
                    printf("To save changes, Select \"Save Contacts\" from the Address Book Menu.\n"); 
                }
                
            }while(validate!=1);
            
            
        break;

        case 2:
            
            printf("\nEditing contact by phone... \n");
            // Search contacts using the existing phone number
            found=searchPhone(addressBook);

            // If no contact is found, stop editing
            if(found==-1)
            {
                printf("No matching contact found.\n");
                break;
            }

            printf("\nEnter the index of the contact you want to edit: ");
            scanf("%d",&found);
            // Index must be greater than zero 
            if(found<=0)
            {
            printf("Entered index is not valid!!\n");
            break;
            }

            do
            {
                // Reset flag for every new phone number
                printf("Enter new valid phone number: ");
                scanf(" %[^\n]",addressBook->contacts[found-1].phone);
                 // Validate the newly entered phone number
                validate=validate_phone(addressBook->contacts[found-1].phone);

                if(validate)
                {    
                    // Check whether the new phone number
                    // already exists in another contact
                    for(int i=0;i<addressBook->contactCount;i++)
                    {
                        // Skip the contact currently being edited.
                        // Otherwise its old phone number can be
                        // compared with itself.
                        if(strcmp(addressBook->contacts[i].phone,addressBook->contacts[found-1].phone)==0)
                        {
                            // Duplicate phone number found
                            printf("\nThis Phone number already exists.\n");
                            flag=1;
                            break;
                        }
                    }
                }    
                else
                    printf("Please enter the valid phone number\n");
                
            }while(validate!=1);
            // Contact is updated only when the phone number
            // is valid and not duplicated.
            if(flag)
            break;

            printf("\nContact updated successfully\n"); 
            printf("To save changes, Select \"Save Contacts\" from the Address Book Menu.\n"); 

        break;

        case 3:
            printf("\nEditing by email id:\n");
            // Search contacts using the existing email ID 
            found=searchEmail(addressBook);

            // If no contact is found, stop editing 
            if(found==-1)
            {
                printf("No matching contact found.\n");
                break;
            }

            printf("\nEnter the index of the contact you want to edit: ");
            scanf("%d",&found);
            
            if(found<=0)
            {
                printf("Entered index is not valid!!\n");
                break;
            }

            do
            {
                // Reset flag for every new email ID
                printf("Enter new valid Email id: ");
                scanf(" %[^\n]",addressBook->contacts[found-1].email);

                // Validate the newly entered email ID
                validate=validate_email(addressBook->contacts[found-1].email);
                if(validate)
                {    
                    flag=1;
                    // Check whether the new email ID
                    // already exists in another contact.
                    for(int i=0;i<addressBook->contactCount;i++)
                    {
                        if(strcmp(addressBook->contacts[i].phone,addressBook->contacts[found-1].phone)==0)
                        {
                            // Compare email IDs to detect duplicates.
                            printf("\nEmail Id already exists. Please enter a different Email Id.\n");
                            // Duplicate email found
                            flag=0;
                            break;
                        }
                    }
                }    
                else
                    printf("Please enter the valid Email Id\n");
                
            }while(validate!=1);

            printf("\nContact updated successfully\n"); 
            printf("To save changes, Select \"Save Contacts\" from the Address Book Menu.\n"); 

        break;

        case 4:

            // Return to the Address Book Main Menu
            printf("Returning to Address Book Menu...\n");
            break;


        default:

            // Handle any choice other than 1 to 4
            printf("Invalid Edit choice. Returning to Address Book Menu...\n");

    }
    
  
}

void deleteContact(AddressBook *addressBook)
{
    printf("\n+---------------------------------------------------+\n");
      printf("|                  DELETE CONTACTS                  |\n");
      printf("+---------------------------------------------------+\n");

    printf("1. Delete by Name\n");
    printf("2. Delete by Phone Number\n");
    printf("3. Delete by Email ID\n"); 
    printf("4. Back to Main Menu\n");

    printf("-----------------------------------------------------\n");     
    printf("Enter the delete choice: ");

    int deleteChoice;
    // Read the delete option entered by the user
    int ret = scanf("%d",&deleteChoice);
    // Check whether the user entered a valid integer
    if(ret!=1)
    {
        // Clear invalid input from the input buffer
        while(getchar() != '\n');
        printf("Invalid choice. Returning to Address Book Menu...\n");
        return;
    }
    int found=0;
    char y_n;
    // Select the deletion method according to user's choice
    switch(deleteChoice)
    {
        case 1:
            printf("\nDeleting by name...\n");
            // Search for the contact using its name
            found=searchName(addressBook);
            if(found==-1)
            {
                printf("Contact not found");
                break;
            }
            printf("\nEnter which index do you want to delete: ");
            scanf("%d",&found);
            // Index must be greater than zero
            if(found<=0)
            {
                printf("Entered index is not valid!!\n");
                break;
            }
            // Ask the user for confirmation before deleting
            printf("Are you sure you want to delete this contact? (Y/N): ");
            scanf(" %c",&y_n);
            // Delete only when user confirms with Y or y
            if(y_n=='Y' || y_n=='y')
            {
                // Shift all contacts after the selected contact
                // one position towards the left.
                for(int j=found-1;j<addressBook->contactCount;j++)
                {
                    addressBook->contacts[j]=addressBook->contacts[j+1];
                }
                // Decrease contact count after successful deletion
                addressBook->contactCount--;
                printf("\nDeleted Successfully...\n");
                printf("To save changes, Select \"Save Contacts\" from the Address Book Menu.\n");
            }
            else
            {
                // User selected N, so cancel the deletion
                printf("Deletion cancelled...\n");
                break;
            } 

        break;

        case 2:
            printf("\nDeleting by phone...\n");
            // Search for the contact using phone number
            found=searchPhone(addressBook);

            // If no matching contact is found, stop deletion
            if(found==-1)
            {
                printf("Contact not found");
                break;
            }
            printf("\nEnter which index do you want to delete: ");
            scanf("%d",&found);
            // Check whether the entered index is valid
            if(found<=0)
            {
                printf("Entered index is not valid!!\n");
                break;
            }
            // Ask for confirmation before deleting
            printf("Are you sure you want to delete this contact? (Y/N): ");
           
            scanf(" %c",&y_n);
            // Continue deletion only if user enters Y or y
            if(y_n=='Y' || y_n=='y')
            {
                // Shift the remaining contacts one position
                // towards the left to fill the deleted position.
                for(int j=found-1;j<addressBook->contactCount;j++)
                {
                    addressBook->contacts[j]=addressBook->contacts[j+1];
                }
                // Reduce total number of contacts 
                addressBook->contactCount--;
                printf("\nDeleted Successfully...\n");
                printf("To save changes, Select \"Save Contacts\" from the Address Book Menu.\n");
            }
            else
            {
                // Cancel deletion if user enters N
                printf("Deletion cancelled...\n");
                break;
            }

        break;
        
        
        case 3:
            printf("\nDeleting by email...\n");
            // Search for the contact using email ID 
            found=searchEmail(addressBook);
            // If no matching contact is found, stop deletion
            if(found==-1)
            {
                printf("Contact not found");
                break;
            }
            printf("\nEnter which index do you want to delete: ");
            scanf("%d",&found);
            // Check whether the entered index is valid 
            if(found<=0)
            {
                printf("Entered index is not valid!!\n");
                break;
            }
            printf("Are you sure you want to delete this contact? (Y/N): ");
            // Ask the user for confirmation
            scanf(" %c",&y_n);
            if(y_n=='Y' || y_n=='y')
            {
                //  Delete only after user confirms 
                // Shift all contacts after the deleted contact
                // one position towards the left.
                for(int j=found-1;j<addressBook->contactCount;j++)
                {
                    addressBook->contacts[j]=addressBook->contacts[j+1];
                }
                // Decrease the total contact count
                addressBook->contactCount--;
                printf("\nDeleted Successfully...\n");
                 printf("To save changes, Select \"Save Contacts\" from the Address Book Menu.\n");
            }
            else
            {
                // User cancelled the deletion
                printf("Deletion cancelled...\n");
                break;
            }
        break;

       case 4:

            /* Return to the Address Book Main Menu */
            printf("Returning to Address Book Menu...\n");
            break;


        default:

            /* Handle any choice other than 1 to 4 */
            printf("Invalid delete choice. Returning to Address Book Menu...\n");
        
    }
    
   
}


int validate_name(char *name)
{
    // Traverse each character of the name
    for(int i=0;name[i]!='\0';i++){
        // First character must be an uppercase letter
        if(i==0){
            if(!(name[i]>='A' && name[i]<='Z'))
            return 0;
        }
        // If current character is a space,
        // the next character must be uppercase
        else if(name[i]==' ')
        {
            if(!(name[i+1]>='A' && name[i+1]<='Z'))
            return 0;
        }
         // Check characters other than space and first character
        else if(!(name[i]>='a' && name[i]<='z'))
        {
            // If the previous character was a space,
            // allow an uppercase letter for the new word
            if(name[i-1]==' ' && (name[i]>='A' && name[i]<='Z'))
            continue;
            // Any other character is invalid
            else
            return 0;
        }
    }
    // All characters satisfy the validation rules
    return 1;
}

int validate_phone(char *phone)
{
    int count=0;
    // Traverse through each character of the phone number
    for(int i=0;phone[i]!='\0';i++)
    {
        // First digit should not be 0
        if(i==0 && phone[i]=='0')
           return 0;
        // Check whether every character is a digit
        else if(!(phone[i]>='0' && phone[i]<='9'))
           return 0;
        // Count the number of digits
        count++;
    }
    // Phone number must contain exactly 10 digits
    if(count==10)
    return 1;
    else 
    return 0;
}

int validate_email(char *email)
{
    int count=0;
    int flag=0;
    int len=strlen(email);

    // Traverse through each character of the email
    for(int i=0;i<len;i++)
    {
         // First character cannot be a digit or '.'
        if(i==0 )
        {
            if((email[i]>='0' && email[i]<='9') || email[i]=='.' )
            return 0;
            
        } 
       // Uppercase letters are not allowed
        if(email[i]>='A' && email[i]<='Z')
        return 0;
        // Spaces are not allowed in email
        if((email[i]==' '))
        return 0;
        // Two consecutive dots are not allowed
        if(email[i]=='.' && email[i+1]=='.')
        return 0;
        // Allow only lowercase letters, digits, '.', '@' and '_'
        if(!((email[i]>='a' && email[i]<='z') || (email[i]>='0' && email[i]<='9') || email[i]=='.' || email[i]=='@' || email[i]=='_') || email[i]=='-')
        return 0;

          // Check for '@' symbol
        if(email[i]=='@')
        {
            // Count number of '@' symbols
            flag++;

            // '@' cannot be the first character
            if(i==0)
                return 0;

            // '.' cannot be immediately before or after '@'
            if((email[i+1]=='.') || (email[i-1]=='.') )
            return 0;
  
        }
        // Validate the part before '@'
        if(flag==0)
        {
            // Count valid characters before '@'
            if((email[i]>='a' && email[i]<='z') || (email[i]>='0' && email[i]<='9') || email[i]=='_')
            count++;
            
            // '-' is not allowed before '@'
            if(email[i] == '-')
                return 0;
        }
          // '_' is not allowed after '@'
        if(flag==1 && email[i]=='_')
        return 0;
        
    }

    // Local part before '@' must contain at least 6 characters
    if(count<6)
    return 0;

    // Exactly one '@' must be present
    if(flag!=1)
    return 0;

     // Email must end with ".com"
    if(strcmp(&email[len-4],".com")!=0)
    return 0;

    // All validation conditions passed
    return 1;
}    
int searchName(AddressBook *addressBook)
{
    int flag=0;
    char search_name[50];
    
    printf("Enter the name to search: ");
    scanf(" %[^\n]",search_name);
    printf("\n");
    printf("-------+-----------------------------+-----------------+--------------------------------+\n");
    printf("%-6s | %-27s | %-15s | %-30s |\n","Sr.No", "Name", "Contact", "Email ID");
    printf("-------+-----------------------------+-----------------+--------------------------------+\n");

     // Traverse all stored contacts
    for(int i=0;i<addressBook->contactCount;i++)
    {
         // Search for the entered name in each contact name
        // strcasestr() performs case-insensitive substring search
        if(strcasestr(addressBook->contacts[i].name,search_name)!=NULL)
        {
            // Display matching contact
            printf("%-6d | %-27s | %-15s | %-30s |\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
             // At least one contact was found
            flag=1;
        }
    }
    printf("-------+-----------------------------+-----------------+--------------------------------+\n");
    // Return success if contact was found
    if(flag)
    {
        return 1;
    }
    // Return -1 if no contact matched
    else
        return -1;
    
}
int searchPhone(AddressBook *addressBook)
{
    int flag=0;
    char search_phone[20];
    
    printf("Enter the phone to search: ");
    scanf(" %[^\n]",search_phone);
    printf("\n");
    printf("-------+-----------------------------+-----------------+--------------------------------+\n");
    printf("%-6s | %-27s | %-15s | %-30s |\n","Sr.No", "Name", "Contact", "Email ID");
    printf("-------+-----------------------------+-----------------+--------------------------------+\n");
     // Traverse all stored contacts
    for(int i=0;i<addressBook->contactCount;i++)
    {
        // Search entered phone number inside stored phone numbers
        if(strstr(addressBook->contacts[i].phone,search_phone)!=NULL)
        {
            // Display matching contact
            printf("%-6d | %-27s | %-15s | %-30s |\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
             // Contact found
            flag=1;
        }
    }
    printf("-------+-----------------------------+-----------------+--------------------------------+\n");
    // Return 1 if at least one contact is found
    if(flag)
    {
        return 1;
    }
    // Return -1 if no contact is found
    else
        return -1;
    
}

int searchEmail(AddressBook *addressBook)
{
    int flag=0;
    char search_mail[20];
    printf("Enter the mail id to search: ");
    scanf(" %[^\n]",search_mail);
    printf("\n");
    printf("-------+-----------------------------+-----------------+--------------------------------+\n");
    printf("%-6s | %-27s | %-15s | %-30s |\n","Sr.No", "Name", "Contact", "Email ID");
    printf("-------+-----------------------------+-----------------+--------------------------------+\n");
    // Traverse all stored contacts
    for(int i=0;i<addressBook->contactCount;i++)
    {
         // Search entered email inside stored email IDs
        if(strstr(addressBook->contacts[i].email,search_mail)!=NULL)
        {
            // Display matching contact
            printf("%-6d | %-27s | %-15s | %-30s |\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            // Contact found
            flag=1;
        }
    }
     printf("-------+-----------------------------+-----------------+--------------------------------+\n");
     // Return 1 if at least one contact is found
    if(flag)
    {
        return 1;
    }
     // Return -1 if no contact is found
    else
        return -1;
    
}

