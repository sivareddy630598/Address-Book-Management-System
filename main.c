#include <stdio.h>
#include<string.h>
#include "contact.h"
/* Structure declaration */

int main()
{
    /* Variable and structre defintion */
    int option;
    struct Address_book addressbook;
    addressbook.contact_count = 0;

    load_contact(&addressbook);

    while (1)
    {
        printf("\nAddress book menu\n"); /* Give a prompt message for a user */
        printf("1.Add contact\n2.Edit contact\n3.Delete contact\n4.search contact\n5.Display contact\n6.Save and Exit\n");
        printf("Enter the option : ");
        scanf("%d", &option);

        switch (option) /* Based on choosed option */
        {
        case 1:
        {
            //create contact
            create_contact(&addressbook);
            break;
        }

        case 2:
        {
             //edit contact
            edit_contact(&addressbook);
            break;
        }
        case 3:
            //delete contact
            delete_contact(&addressbook);
            break;

        case 4:
        { 
            //search contact
            search_contacts(&addressbook);
            break;
        }
        case 5:
        {
            //list contact
            printf("List contacts:\n");
            list_contacts(&addressbook);
            break;
        }

        case 6:
        //save contact in file.
            printf("Info: Save and Exit \n");
            save_contacts(&addressbook);
            return 0;


        default:
            printf("Invalid option \n");
            
        }
    }
    return 0;
}
