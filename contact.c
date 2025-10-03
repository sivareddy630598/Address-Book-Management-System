#include <stdio.h>
#include "contact.h"
#include<string.h>
#include<ctype.h>
/*/------------------------------------------------
-> Project      : Address Book Management System
-> File         : contact.c / contact.h / main.c / data.txt
-> Name         : K Siva Prasad Reddy
-> Date         : 31-Aug-2025
-> Description  :
->    This project is a console-based Address Book Management System.

->    implemented in C. It allows users to efficiently manage contact.

->    information including Name, Mobile Number, and Mail ID. The system is designed to be simple,
    user-friendly, and robust with proper user input.

->    validation and persistent File storage.

->    Main functionalities include:

        -> Adding new contacts: Users can add multiple contacts at a time, with automatic validation to ensure
            correct format and uniqueness.

        -> Listing contacts: Display all stored contacts in a well-formatted table for easy readability.

    -> Searching contacts: Search by Name, Mobile Number, or Mail ID with case-insensitive matching.
        Handles multiple results and allows user selection.

    -> Editing contacts: Update any individual field or all fields of a contact. Ensures input validation after editing.

    -> Deleting contacts: Remove contacts from the address book with confirmation to avoid accidental deletions.

    -> Saving contacts: Automatically or manually save contacts to a file (data.txt) for persistent storage,
    allowing data retrieval on program restart.

    Input validation:

    -> Name: Only alphabets and spaces are allowed. First character must be an alphabet.

    -> Mobile Number: Must be exactly 10 digits, contain only numbers,and be unique.

    -> Mail ID: Must follow standard email format with one '@', valid local and domain parts, and uniqueness ensured.

Features     :

    -> Interactive menu-driven interface for easy use.

    -> Alphabetical sorting of contacts by Name for organized display.

    -> Handles multiple search results and allows selection of correct contact for editing or deleting.

    -> Supports up to 100 contacts with persistent file storage.

    -> Detailed success and error messages for user guidance.

Usage Notes :

    -> Ensure the data file (data.txt) exists in the same directory or the program will start with an empty address book.
    -> Use valid and unique data to avoid errors or duplicates.
    -> Menu options guide the user through all available operations.

***************************************************************************** */

/* Function definitions */
//load contact details in struct contact_details 
 void load_contact(struct Address_book *addressbook)
 {
    //open the file and read the data
    FILE* fp=fopen("data.txt","r");
    if (fp == NULL) {
        printf("Error opening file for reading!\n");
        return;
    }
    //read the contact_count
    fscanf(fp,"#%d\n",&addressbook->contact_count);
    //read the contact_details
    for(int i=0;i<addressbook->contact_count;i++)
    {
        fscanf(fp,"%[^,],%[^,],%[^\n]\n",addressbook->contact_details[i].Name,
            addressbook->contact_details[i].Mobile_number,
            addressbook->contact_details[i].Mail_ID);

    }
    fclose(fp);

 }

// Validate Name
void valid_name(char* name)
{
    int duplicate=1;
    do
    {
        duplicate=0;
        scanf(" %[^\n]",name);
        // First letter must be alphabet
        if(!isalpha(name[0])) {
        printf("First letter must be an alphabet.Try again\n");
        duplicate=1;
    }
   // Validate all characters
    for(int i=0;name[i]!='\0';i++)
    {
             if(!isalpha(name[i])&&name[i]!=' ')
             {
                  printf("The name must contain only alphabets and spaces.Try again\n");
                  duplicate=1;
                  break;
            }
    }
 } while (duplicate);
    printf("----------------------------------------------\n");
    printf("Name is valid: %s\n", name);
    printf("----------------------------------------------\n");
}

// Validate Mobile Number

void valid_mobile_number(char* mobile_number,struct Address_book *addressbook)
{
    int duplicate=1;
        do
        {
         duplicate=0;
         int n=1;
         do
         {
            n=0;
            scanf(" %s",mobile_number);
           // Length check
            if (strlen(mobile_number) != 10)
            {
                  printf("The number must contain exactly 10 digits.Try again\n");
                  n=1;
            }
       //Digit check.
        for (int k = 0; mobile_number[k]!='\0'; k++)
         {
            if (!isdigit(mobile_number[k]))
            {
                printf("The mobile number must contain only digits.Try again\n");
                n=1;
                break;
            }
         }
         } while (n);
         // Duplicate check
         for(int j=0;j<addressbook->contact_count;j++)
         {
            if(strcmp(addressbook->contact_details[j].Mobile_number,mobile_number)==0)
            {
                printf("The number is already present. Give a different one.\n");
                duplicate=1;
                break;
            }
         }
         if (!duplicate) {
            printf("----------------------------------------------\n");
            printf("The number is valid\n");
            printf("----------------------------------------------\n");
        }
        } while (duplicate);
}

// Validate Mail ID

void valid_mail_id(char* mail_id, struct Address_book *addressbook)
{
    int duplicate = 1;
    do
    {
        duplicate = 0;
        int n = 1;
        do
        {
            n=0;
            scanf(" %s", mail_id);
            //Find the position of '@'
            int at_count = 0, at_pos = -1;
            for (int i = 0; mail_id[i] != '\0'; i++)
            {
                if (mail_id[i] == '@')
                {
                    at_count++;
                    at_pos = i;
                }
            }
           // Count '@'
            if (at_count != 1)
            {
                printf("The mail must contain exactly one '@' symbol.Try again\n");
                n = 1;
                continue;
            }
            // Validation rules
            if (at_pos < 5)
            {
                printf("The mail must contain at least 5 characters before '@'.Try again\n");
                n = 1;
                continue;
            }
            //Frist letter lowercase only
            if (!islower(mail_id[0]))
            {
                printf("The first letter of mail ID must be a lowercase letter.Try again\n");
                n = 1;
                continue;
            }
            //mail id can not end with '.'
            if (mail_id[at_pos + 1] == '.')
            {
                printf("The domain cannot start with '.'.Try again\n");
                n = 1;
                continue;
            }
            
            if (at_pos == strlen(mail_id) - 1)
            {
                printf("The domain cannot be empty after '@'.Try again\n");
                n = 1;
                continue;
            }
        // Validate local part
            for (int i = 0; i < at_pos; i++)
            {
                if (!islower(mail_id[i]) && !isdigit(mail_id[i]))
                {
                    printf("The mail must contain only lowercase letters and digits before '@'.Try again\n");
                    n = 1;
                    break;
                }
            }
            if (n) continue;

            // Validate domain
            int has_letter = 0, has_dot = 0;
            int last_dot_pos = -1;
            for (int i = at_pos + 1; mail_id[i] != '\0'; i++)
            {
                if (isalpha(mail_id[i]))
                    has_letter = 1;
                if (mail_id[i] == '.')
                {
                    has_dot = 1;
                    last_dot_pos = i;
                }
                if (!isalnum(mail_id[i]) && mail_id[i] != '.' && mail_id[i] != '-')
                {
                    printf("The domain must contain only lowercase letters, digits, '.' or '-'.Try again\n");
                    n = 1;
                    break;
                }
            }
            if (n) continue;
            if (!has_letter)
            {
                printf("The domain must contain at least one letter after '@'Try again\n");
                n = 1;
                continue;
            }
            if (!has_dot)
            {
                printf("The domain must contain at least one '.' after '@'.Try again\n");
                n = 1;
                continue;
            }
            if (mail_id[strlen(mail_id) - 1] == '.')
            {
                printf("The domain cannot end with '.'Try again\n");
                n = 1;
                continue;
            }
        } while (n);
     // Duplicate mail check
        for (int j = 0; j < addressbook->contact_count; j++)
        {
            if (strcmp(addressbook->contact_details[j].Mail_ID, mail_id) == 0)
            {
                printf("This mail ID already exists! Enter a different one.\n");
                duplicate = 1;
                break;
            }
        }
        if (!duplicate)
        {
            printf("--------------------------------------\n");
            printf("The mail id is valid \n");
            printf("--------------------------------------\n");
        }

    } while (duplicate);
}

//Create Contact

void create_contact(struct Address_book *addressbook)
{
     int j=1;
    while(j)
    {
        printf("-------------------------------------------------------\n");
        printf("Enter the contact details of  %d\n", addressbook->contact_count+1 );
        printf("-------------------------------------------------------\n");
        char name[32];
        printf("enter the name: ");
        //call for name validition
        valid_name(name);
        strcpy(addressbook->contact_details[addressbook->contact_count].Name,name);
        //call for mobile number validition
        char mobile_number[11];
        printf("enter the number: ");
        valid_mobile_number(mobile_number,addressbook);
        strcpy(addressbook->contact_details[addressbook->contact_count].Mobile_number,mobile_number);
        char mail_id[35];
          printf("Enter the mail id: ");
          //call for mail validiton
         valid_mail_id(mail_id,addressbook);
         strcpy(addressbook->contact_details[addressbook->contact_count].Mail_ID,mail_id);
         printf("-------------------------------------------------------\n");
         printf("sucessfully Enter the contact details of %d\n",  addressbook->contact_count + 1);
         printf("-------------------------------------------------------\n");
    
        addressbook->contact_count++;
        printf("\n");
    printf("Do you want to create more contacts? (1 = Yes, 0 = No):");
    scanf("%d",&j);
    }
}

// List All Contacts

void list_contacts(struct Address_book *addressbook)
{
    printf("+------+--------------------+-----------------------------+--------------+\n");
    printf("| No.  | Name               | Mail_ID                     | Mobile       |\n");
    printf("+------+--------------------+-----------------------------+--------------+\n");
    
    for (int i = 0; i < addressbook->contact_count; i++) {
        printf("| %-4d | %-18s | %-27s | %-12s |\n", 
               i + 1, 
               addressbook->contact_details[i].Name, 
               addressbook->contact_details[i].Mail_ID, 
               addressbook->contact_details[i].Mobile_number);
    }

    printf("+------+--------------------+-----------------------------+--------------+\n");
}

// Search Contact by mobile_number

int search_Mobile_Number(struct Address_book *addressbook)
{
    //enter the  mobile number and compare
     char mobile_number[11];
          printf("Enter Mobile_number to search: ");
          scanf("%s", mobile_number);
          for (int i = 0; i < addressbook->contact_count; i++) {
            if (strcmp(addressbook->contact_details[i].Mobile_number,mobile_number)==0) {
                printf("\n");
                printf("contact found:\n");
               printf("+------+--------------------+-----------------------------+--------------+\n");
               printf("| No.  | Name               | Mail_ID                     | Mobile       |\n");
               printf("+------+--------------------+-----------------------------+--------------+\n");
              printf("| %-4d | %-18s | %-27s | %-12s |\n", 
                i+1, 
               addressbook->contact_details[i].Name, 
               addressbook->contact_details[i].Mail_ID, 
               addressbook->contact_details[i].Mobile_number);
              printf("+------+--------------------+-----------------------------+--------------+\n");
               //contact found return index
              return i;
                 }
            }
            //contact not found return -1
            return -1;
}

// Search Contact by mail id

int search_mail_id(struct Address_book *addressbook)
{
     char mail[35];
          printf("Enter mail_id to search: ");
          scanf("%s", mail);
          //compare the mail id
          for (int i = 0; i < addressbook->contact_count; i++) {
            if (strcmp(addressbook->contact_details[i].Mail_ID,mail)==0) {
                printf("\n");
                printf("contact found:\n");
                printf("+------+--------------------+-----------------------------+--------------+\n");
                printf("| No.  | Name               | Mail_ID                     | Mobile       |\n");
                printf("+------+--------------------+-----------------------------+--------------+\n");
                printf("| %-4d | %-18s | %-27s | %-12s |\n", 
                i+1, 
               addressbook->contact_details[i].Name, 
               addressbook->contact_details[i].Mail_ID, 
               addressbook->contact_details[i].Mobile_number);
               printf("+------+--------------------+-----------------------------+--------------+\n");
               //contact found return index 
               return i;
                 }
            }
            //contact not found return -1
            return -1;
}

// Search Contact by name

int search_name(struct Address_book* addressbook)
{
             char name[35];
             int count=0;
             int indexes[50];
            printf("Enter name to search: ");
            scanf(" %[^\n]", name);
            //compare the name and count  same name are present
            for (int i = 0; i < addressbook->contact_count; i++) {
              if (strcasecmp(addressbook->contact_details[i].Name, name) == 0) {
                 indexes[count++] = i;
                }
             }
             //contact not present
             if (count == 0) {
              printf(" No contact found with this name.\n");
              return -1;//contact not found return -1
                }

        
        printf("+------+--------------------+-----------------------------+--------------+\n");
        printf("| %-4s | %-18s | %-27s | %-12s |\n",
           "Idx", "Name", "Mail ID", "Mobile No.");
        printf("+------+--------------------+-----------------------------+--------------+\n");

        // Show all matches
        for (int k = 0; k < count; k++) {
          int i = indexes[k];
             printf("| %-4d | %-18s | %-27s | %-12s |\n",
               k + 1,
               addressbook->contact_details[i].Name,
               addressbook->contact_details[i].Mail_ID,
               addressbook->contact_details[i].Mobile_number);
         printf("+------+--------------------+-----------------------------+--------------+\n");
        }

         if (count == 1) {
            printf("Contact found.\n");
            return indexes[0];  // only one contact present return its index
        }

        // Multiple matches
        int choice;
        printf("Multiple contacts found. Select index (1-%d): ", count);
        scanf("%d", &choice);

         if (choice >= 1 && choice <= count) {
        printf("Contact selected.\n");
        return indexes[choice - 1];  // return actual index
        } else {
        printf(" Invalid selection.\n");
        return -1;
        }
}

// Search contacts in  addressbook

void search_contacts(struct Address_book *addressbook)
{
    
    //search by name ,mobile number,mail id
    int index=-1;
    while(1)
    {
        printf("\n");
         printf("Search Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : ");
         int n;
         scanf("%d",&n);
         //search by name
         if(n==1)
         {
            index=search_name(addressbook);
            if(index==-1)
            {
                printf("...contact not found...Search again\n");
            }
         }
         else if(n==2)//search by mobile number
         {
            index=search_Mobile_Number(addressbook);
            if(index==-1)
            {
                printf("...contact not found...Search again\n");
            }
        }
        else if(n==3)//search by mail id
        {
            index=search_mail_id(addressbook);
            if(index==-1)
            {
                printf("...contact not found...Search again\n");
            }
        }
        else if(n==4)//exit the search contact menu
        {
            return;
        }
        else
        {
            printf("Invalid choice.\n");
        }
  
    } 
}

//Edit contacts in addressbook
void edit_contact(struct Address_book *addressbook)
{
    int res=-1;
    //search contact for editing
    while(1)
    {
        printf("\n");
      printf("Search Contact  for editing : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : ");
         int n;
         scanf("%d",&n);
         if(n==1)
         {
            res=search_name(addressbook);
            
         }
         else if(n==2)
         {
            res=search_Mobile_Number(addressbook);
            
        }
        else if(n==3)
        {
            res=search_mail_id(addressbook);
        }
        else if(n==4)
        {
             printf("Exiting edit menu.\n");
             return;
        }
        else
        {
            printf("Invalid choice.Try again    \n");
        }
        if(res!=-1)
        {
            break;
        }
        else
        {
            printf("Contact not found, try again...\n");
        }
    }
//edit contact by name,mobile number,mail id 
    int repeat=1;
    while(repeat)
    {
        printf("Edit Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4. Edit All\n5. Exit\nEnter the option : ");
        int n;
        scanf("%d",&n);
        //edit name
        if(n==1)
        {
                 printf("Enter new name: ");
                 char name[35];
                 //check for valid name or not 
                 valid_name(name);
                strcpy(addressbook->contact_details[res].Name,name);
                printf("\n");
                printf("Name updated successfully!\n");
            
            
        }
        else if (n==2)//edit mobile number
        {
            
                 printf("Enter new mobile number: ");
                 char mobile_number[11];
                 //valid mobile number or not
                 valid_mobile_number(mobile_number,addressbook);
                 strcpy(addressbook->contact_details[res].Mobile_number,mobile_number);
                 printf("\n");
                printf("Mobile number updated successfully!\n");
            
        }
        else if(n==3)//edit mail id
        {
                printf("Enter new mail ID: ");
               char mail_id[35];
               //valid mail id or not
               valid_mail_id(mail_id,addressbook);
               strcpy(addressbook->contact_details[res].Mail_ID,mail_id);
                printf("\n");
                printf("Mail ID updated successfully!\n");
            
        }
        else if(n==4)//edit all details 
        {
            printf("Edit all details\n");
            printf("\n");
            //check validition
                printf("Enter new name: ");
                char name[35];
                valid_name(name);
                strcpy(addressbook->contact_details[res].Name,name);
                printf("Enter new mobile number: ");
                char mobile_number[11];
                 valid_mobile_number(mobile_number,addressbook);
                 strcpy(addressbook->contact_details[res].Mobile_number,mobile_number);
                 char mail_id[35];
                 valid_mail_id(mail_id,addressbook);
                 strcpy(addressbook->contact_details[res].Mail_ID,mail_id);
                printf("\n");
                printf("All fields updated successfully!\n");
        }
        else if(n==5)//exit for edit 
        {
            printf("Exit the edit contact successfully\n");
            return;
        }
        else
        {
            printf("Invalid choice:Try again\n");
        }    
    }
}
//delete contact

void delete_contact(struct Address_book *addressbook)
{
    
     if (addressbook->contact_count == 0) {
        printf("No contacts available to delete.\n");
        return;
    }
    int repeat=1;
    //search contact for deleting 
    while(repeat)
    {
    int index=-1;
    while(1)
    {
      printf("Search Contact  for deleting : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : ");
         int n;
         scanf("%d",&n);
         if(n==1)
         {
            index=search_name(addressbook);
            
         }
         else if(n==2)
         {
            index=search_Mobile_Number(addressbook);
            
        }
        else if(n==3)
        {
            index=search_mail_id(addressbook);
        }
        else if(n==4)
        {
             printf("Exiting delete menu.\n");
             return;
        }
        else
        {
            printf("Invalid choice.Try again    \n");
        }
        if(index!=-1)
        {
            break;
        }
        else
        {
            printf("Contact not found, try again...\n");
        }
  
    }
    //delete contact 
    for(int i=index;i<addressbook->contact_count-1;i++)
    {
        addressbook->contact_details[i]=addressbook->contact_details[i+1];
    }
    addressbook->contact_count--;
    printf("\n");
    printf("Contact deleted successfully!\n");
    printf("\n");
    printf("Do yo want to delete one more contact (1-yes 0-no)");
    scanf("%d",&repeat);
}
    
}
// arrange the details in alphabet order
void sort_contact_by_name(struct Address_book *addressbook)
{
    for(int i=0;i<addressbook->contact_count-1;i++)
    {
        for(int j=i+1;j<addressbook->contact_count;j++)
        {
            if(strcasecmp(addressbook->contact_details[i].Name,addressbook->contact_details[j].Name)>0)
            {
                struct Contact_data temp=addressbook->contact_details[i];
                addressbook->contact_details[i]=addressbook->contact_details[j];
                addressbook->contact_details[j]=temp;
            }
        }
    }
}
//save contacts in file
void save_contacts(struct Address_book *addressbook)
{
    sort_contact_by_name(addressbook);
    //open file in write mode
    FILE* fp=fopen("data.txt","w");
    if (fp == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }
    fprintf(fp,"#%d\n",addressbook->contact_count);
    //write the contact details in file
    for(int i=0;i<addressbook->contact_count;i++)
    {
        fprintf(fp,"%s,%s,%s\n",addressbook->contact_details[i].Name,addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i].Mail_ID);
    }
    
    fclose(fp);
}
