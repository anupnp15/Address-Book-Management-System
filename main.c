/*
 * Name    : Anoop N P
 * Roll No : 26022_309
 *
 * Project : Address Book Management System
 *
 * Description:
 * This program allows users to create, search, edit, delete,
 * and list contacts. It also supports saving contact details
 * to a file and exiting the application.
 */

#include <stdio.h>
#include <stdlib.h>
#include "contact.h"

/*
 * Function Name : main
 * Description   : Displays the menu and handles user choices.
 * Return Type   : int
 */
int main(void)
{
    int choice;
    int result;
    AddressBook addressBook;

    initialize(&addressBook); // Initialize the address book.

    do
    {
        // Display the main menu.
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Save and Exit\n");
        printf("7. Exit without saving\n");
        printf("Enter your choice: ");

        // Read and validate the user's menu choice.
        result = scanf("%d", &choice);

        if (result != 1)
        {
            printf("Invalid input! Please enter a number from 1 to 7.\n");

            // Clear invalid input from the input buffer.
            while (getchar() != '\n')
            {
                // Discard unwanted characters.
            }

            continue; // Display the menu again.
        }

        // Execute the operation selected by the user.
        switch (choice)
        {
            case 1:
                createContact(&addressBook); // Create a new contact.
                break;

            case 2:
                searchContact(&addressBook); // Search for a contact.
                break;

            case 3:
                editContact(&addressBook); // Edit an existing contact.
                break;

            case 4:
                deleteContact(&addressBook); // Delete a contact.
                break;

            case 5:
                listContacts(&addressBook); // Display all contacts.
                break;

            case 6:
                printf("Saving and exiting...\n");
                saveAndExit(&addressBook); // Save contacts and exit.
                return 0; // Exit after saving.

            case 7:
                printf("Exiting without saving...\n");
                return 0; // Exit without saving changes.

            default:
                // Handle choices outside the valid range.
                printf("Invalid choice! Please enter a number from 1 to 7.\n");
                break;
        }

    } while (1); // Continue until the user selects an exit option.

    return 0;
}