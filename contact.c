#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook) 
{
 // Sort contacts based on the chosen criteria
 if(addressBook->contactCount==0)                                     //Running loop to check if contactcount is 0;
 {
 printf("No contacts saved to display.\n");
 return;   
 }

 printf("\n=========== |CONTACT LIST| ==============\n");
 for(int i=0;i<addressBook->contactCount;i++)                        //Running loop to display all the contacts saved in list
 {
printf("%d. %s| %s |%s\n",i+1,
    addressBook->contacts[i].name,
    addressBook->contacts[i].phone,
    addressBook->contacts[i].email);
 }    
}

void initialize(AddressBook *addressBook) 
{
    addressBook->contactCount = 0;
    populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);                               //loading the conatcts from the addressBook 
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}
///// name validation
void name_validation(char name[])
{
    int flag;                                                           //taking the entered input as correct
    do
    {
        flag=0;
        int i;
        printf("Enter your Name:");
        scanf(" %[^\n]",name);
        getchar();

        for(i=0;name[i]!='\0';i++)                                        //Running loop to check if user entered name is correct
        {
            if((name[i]>='A' && name[i]<='Z')||(name[i]>='a' && name[i]<='z')||(name[i]==' '|| name[i]=='.'))
            {
                flag=0;
            }
        
            else
            {
                flag=1;                                                       //rest anything entered apart from char is wrong
                break;
            }
            
        }
        if(flag==1) 
        {
            printf("Invalid name!,please enter your name again\n");
        }  
    } while (flag);     
}
//// email validation
void email_validation(char email[])
{
int flag;

    do
    {
        flag = 0;
        printf("Enter your Email-Id: ");
        scanf("%[^\n]", email);
        getchar();

        // checking for invalid character
        for (int i = 0; email[i] != '\0'; i++)                                    //Running the loop to check if user entered email is correct
        {
            if ((email[i] >= 'a' && email[i] <= 'z') ||
                (email[i] >= 'A' && email[i] <= 'Z') ||
                (email[i] >= '0' && email[i] <= '9') ||
                email[i] == '@' || email[i] == '.' || email[i] == '_')
            {
                flag=0;                                                           // entred is a valid character
            }
            else
            {
                flag = 1;
                break;
            }
        }

        // checking if '@' and '.' come after name 
        int at_position = -1, dot_position = -1;
        for (int i = 0; email[i] != '\0'; i++)
        {
            if (email[i] == '@')
                at_position = i;
            else if (email[i] == '.')
                dot_position = i;
        }

        if (at_position == -1 || dot_position == -1 || dot_position < at_position)//checking if the user as entered '@' and '.' before name 
            flag = 1;

        if (flag == 1)
            printf("Invalid input!! please enter your Email-Id again.\n");

    } while (flag);

    printf("Valid email: %s\n", email);
}
/////phone number validation
void phone_validation(char phone[])
{
    int flag;
    do
    {
        flag =0;
        printf("Enter your phone number: ");
        scanf(" %[^\n]",phone);
        getchar();
        int len = strlen(phone);                
        if(len == 10)                            
        {                       
            for(int i=0;i<len;i++)                                                        //Running the loop to check if user has entered proper 10 numbers            
            {
                if(phone[i] >= '0' && phone[i] <= '9')   
                {
                    flag = 0;
                }
                else
                {
                    flag = 1;                                                             //the entered number has char or special char
                    printf("Invalid number!!,Please enter again\n");
                    break;
                }
            }
        }
        else
        {
            flag = 1;                                                                   //the number entered does not have 10 numbers
            printf("Invalid number!!,Enter 10 numbers\n");
        }
    }while(flag);
}
void createContact(AddressBook *addressBook)
{
    char name[50];
    char email[50];
    char phone[20];
    name_validation(name);                                                             //Function call to validate name
    email_validation(email);                                                          //Function call to validate email
    phone_validation(phone);                                                         //Function call to validate phone

    strcpy(addressBook->contacts[addressBook->contactCount].name,name);               //Storing name,phone,email data into the structure in contact.h
    strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email,email);
    addressBook->contactCount++;                                                      //Incrementing the contact count
    printf("==============contact saved========================");
}
void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */


    if (addressBook->contactCount == 0) 
    {
        printf("No contacts available to search.\n");
        return;
    }
    int search;                                                                         
    char name[50],phone[20],email[50];                                                  // Taking temporary variable to serach 
    int found;                                                                         //Marking flag as found
    do
    {
    printf("-----Search by the below mentioned criteria.-----\n");                      // asking the user search based on name,phone,email-Id
    printf("1. By Name\n");
    printf("2. By phone number\n");
    printf("3. By Email-Id\n");
    printf("Enter option to search: ");
    scanf("%d", &search);
    getchar();                                                                             // Clear newline                                                                            
    if(search < 1 || search > 3)                                                           // validating if user as entered within the given Range 
    {
        printf("Invalid search option. Please renter the search option to search.\n");
        continue;
    }                                                                               
    switch (search) 
    {
        case 1:
            name_validation(name);                                                                 // Validating Name
            found = 0;
            for (int i = 0; i < addressBook->contactCount; i++) 
            {
                if (strcmp(addressBook->contacts[i].name,name) == 0)                             // Comparing Names to search the conatct
                {
                    printf("Contact found:\n");
                    printf("Name: %s\n", addressBook->contacts[i].name);                          // if contact found the contacts will be displayed
                    printf("Phone: %s\n", addressBook->contacts[i].phone);
                    printf("Email: %s\n", addressBook->contacts[i].email);
                    found = 1;                                                                    
                }
            }
            if (!found)                                                                          // if contact name is not found 
            {
                printf("Contact not found with name: %s\n",name);
            }
            break;
        case 2:
            phone_validation(phone);                                                           // Validating phone number                       
            found = 0;
            for (int i = 0; i < addressBook->contactCount; i++)
             {
                if (strcmp(addressBook->contacts[i].phone, phone) == 0)        // Comparing Phones numbersto search
                {
                    printf("Contact found:\n");
                    printf("Name: %s\n", addressBook->contacts[i].name);     // if contact found the contacts will be displayed
                    printf("Phone: %s\n", addressBook->contacts[i].phone);
                    printf("Email: %s\n", addressBook->contacts[i].email);
                    found = 1;                                              // Set found flag to indiacte that contact is found.
                }
            }
            if (!found) 
            {
                printf("Contact not found with phone number: %s\n", phone);
            }
            break;
        case 3:
            email_validation(email);  // Validate email
            found = 0;
            for (int i = 0; i < addressBook->contactCount; i++) 
            {
                if (strcmp(addressBook->contacts[i].email,email) == 0)    // Compare Email-Id with Email-Id in the addressbook
                {                                                               
                    printf("Contact found:\n");
                    printf("Name: %s\n", addressBook->contacts[i].name);
                    printf("Phone: %s\n", addressBook->contacts[i].phone);
                    printf("Email: %s\n", addressBook->contacts[i].email);
                    found = 1;                                                // Set found flag to indicate Email-Id is matched.
                }
            }
            if (!found) 
            {
                printf("Contact not found with email: %s\n",email);
            }
            break;
        default:
            printf("Invalid option. Please reenter the option to search.\n");    // if search option is inavlid  
            break;
    }
    }while(search<1 || search>3);                                             // Loop until a valid search option is entered
}
void editContact(AddressBook *addressBook)
{
    int choice;
    char searchValue[50];
    int found = 0;

    if (addressBook->contactCount == 0)
    {
        printf("No contacts available to edit.\n");
        return;
    }

    do
    {
        printf("\n===== Edit Contact Menu =====\n");
        printf("1. Edit by Name\n");
        printf("2. Edit by Phone Number\n");
        printf("3. Edit by Email\n");
        printf("4. Exit to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 4)
        {
            printf("Returning to main menu...\n");
            break;
        }

        if (choice < 1 || choice > 3)
        {
            printf("Invalid choice! Please try again.\n");
            continue;
        }

        if (choice == 1)
            printf("Enter the name to edit: ");
        else if (choice == 2)
            printf("Enter the phone number to edit: ");
        else
            printf("Enter the email to edit: ");

        scanf(" %[^\n]", searchValue);
        getchar();

        found = 0;

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if ((choice == 1 && strcmp(addressBook->contacts[i].name, searchValue) == 0) ||             //comparing the Entred name ,phone,Email-Id with the stored in the addressBook
                (choice == 2 && strcmp(addressBook->contacts[i].phone, searchValue) == 0) ||
                (choice == 3 && strcmp(addressBook->contacts[i].email, searchValue) == 0))
            {
                found = 1;                                                                                  //name,Email-Id,phone found
                printf("\nContact found!\n");
                printf("Name : %s\n", addressBook->contacts[i].name);                                        //Display the contacts stored
                printf("Phone: %s\n", addressBook->contacts[i].phone);
                printf("Email: %s\n", addressBook->contacts[i].email);

                int editChoice;                                                                             //user Entering choice for editing
                printf("\nWhat do you want to edit?\n");
                printf("1. Name\n");
                printf("2. Phone\n");
                printf("3. Email\n");
                printf("4. Cancel\n");
                printf("Enter your choice: ");
                scanf("%d", &editChoice);
                getchar();                                                                                      //clear buffer and space

                switch (editChoice)                                                                            //using switch case for choices
                {
                    case 1:
                        name_validation(addressBook->contacts[i].name);                                         //validating the name and storing the name in addressBook 
                        printf("Name updated successfully!\n");
                        break;

                    case 2:
                        phone_validation(addressBook->contacts[i].phone);                                     //validating phone number and storing that number in addressBook
                        printf("Phone updated successfully!\n");
                        break;

                    case 3:
                        email_validation(addressBook->contacts[i].email);                                     //validating Email-Id and storing that Email-Id in addressBook
                        printf("Email updated successfully!\n");
                        break;

                    case 4:
                        printf("Edit cancelled.\n");                                                         //If the user wishes to cancel editing his name ,phone ,Email-Id 
                        break;

                    default:
                        printf("Invalid choice!\n");                                                          //if user enters inavlid option
                        break; 
                }

                printf("\nContact update completed.\n");
                break;
            }
        }

        if (!found)                                                                                             //If not found the contact will not be shown
            printf("Contact not found.\n");

        //  After one complete edit, go back to main menu
        break;

    } while (1);
}



void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    if (addressBook->contactCount == 0) 
    {
        printf("No contacts available to search.\n");
        return;
    }
    int index;
    listContacts(addressBook);                                                                                    // listing the conatact so user to select the conatct index that has to deleted
    do
    {
        printf("Enter the index of the contact to delete : ");                                                      // selecting the index to delete the conatact details
        scanf("%d", &index);
        getchar();                                                                                                  // Clear newline
    } while(index < 1 || index > addressBook->contactCount);
    index--;
    char confirm[10];                                                                                                  // Convert to 0 index
    printf("Are you sure you want to delete contact  index %d ? (yes/no): ", index + 1);                             //asking confirmation from the user to delete the contact
    scanf("%s", confirm);
    getchar();                                                                                                      // Clear newline
    if (strcmp(confirm, "yes") != 0)                                                                               // Confirm deletion
    {
        printf("Deletion cancelled.\n");
        return;
    }
    else
    {
        printf("Deleting contact...\n");
        for (int i = index; i < addressBook->contactCount - 1; i++)
        {
            addressBook->contacts[i] = addressBook->contacts[i + 1];
        }
    }
    addressBook->contactCount--;                                                                              // updating the contact count by reducing by 1

    printf("Contact deleted successfully!\n");
   
}
