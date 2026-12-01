#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"

// Global Declaration
int Index[100];
int Count;

// Displays all contacts in a formatted table.
// Shows a message and returns if no contacts are available.
void listContacts(AddressBook *addressBook) {
    if (addressBook->contactCount == 0) {
        printf("\n⚠ No Contacts Available\n");
        return;
    }

    // Elegant Title Header
    printf("\n┌────────────────────────────────────────────────────────────────────────┐\n");
    printf("│                              CONTACT LIST                              │\n");
    printf("└────────────────────────────────────────────────────────────────────────┘\n");

    // Table Header
    printf("┌──────┬──────────────────────┬──────────────┬───────────────────────────┐\n");
    printf("│ ID   │ Name                 │ Mobile No.   │ Email ID                  │\n");
    printf("├──────┼──────────────────────┼──────────────┼───────────────────────────┤\n");

    // Table Rows
    for (int i = 0; i < addressBook->contactCount; i++) {
        printf("│ %-4d │ %-20s │ %-12s │ %-25s │\n",
               i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);

        // Print separator between rows, or the bottom border for the final row
        if (i < addressBook->contactCount - 1) {
            printf("├──────┼──────────────────────┼──────────────┼───────────────────────────┤\n");
        } else {
            printf("└──────┴──────────────────────┴──────────────┴───────────────────────────┘\n");
        }
    }
    printf("\n");
}


// Initializes the contact count and loads saved contacts.
// Restores previously stored contact details from the file.
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;

    loadContactsFromFile(addressBook);
}


// Saves all contacts before terminating the program.
// Uses EXIT_SUCCESS to indicate successful termination.
void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


// Accepts and validates name, mobile number, and email.
// Adds the contact only after all validations succeed.
void createContact(AddressBook *addressBook)
{
    if(addressBook->contactCount >= MAX_CONTACTS){
        printf("Address Book is full.\n");
        return;
    }

    int isvalid;
    int retry;
    char name[50];

    retry = -1;
    while(retry == -1){
        printf("Enter your Name : ");
        scanf(" %[^\n]",name);

        isvalid = validatename(name);
        retry = attempt(isvalid);
    }
    if (retry == 0){
        return;
    }

    char number[20];

    retry = -1;
    while(retry == -1){
        printf("Enter your Mobile number : ");
        scanf(" %[^\n]",number);
        // Validate phone number format
        isvalid = validatenumber(number);
        if(isvalid){
            // Check uniqueness only if valid
            isvalid = UniqueNumber(addressBook,number);
        }
        retry = attempt(isvalid);
    }
    if(retry == 0){
        return;
    }

    char mail[50];

    retry = -1;
    while(retry == -1){
        printf("Enter your email-id : ");
        scanf(" %[^\n]",mail);
        isvalid = validatemail(mail);
        if(isvalid){
            isvalid = UniqueMail(addressBook,mail);
        }
        retry = attempt(isvalid);
    }
    if(retry == 0){
        return;
    }

    // Store validated details in the next available position.
    // Increment contactCount only after adding all contact fields.
    int index = addressBook->contactCount;
    strcpy(addressBook->contacts[index].name,name);
    strcpy(addressBook->contacts[index].phone,number);
    strcpy(addressBook->contacts[index].email,mail);

    addressBook->contactCount++;

    printf("Contact added successfully.\n");

}


// Searches contacts using name, mobile number, or email.
// Validates the search key and displays all matching records.
void searchContact(AddressBook *addressBook)
{
    /* Define the logic for search */
    int UserChoice; // Stores user's search option
    int isvalid,retry; // Validation and retry control
    char key[50]; // Stores search input

    // Check if address book is empty
    if(addressBook->contactCount==0){
        printf("No contacts available\n");
        return;
    }

    // Display search menu
    printf("Search:\n");
    printf("1.Search By Name\n");
    printf("2.Search By Mobile Number\n");
    printf("3.Search By Mail Id\n");
    printf("4.Exit\n");
    printf("Enter your choice : ");

    if (scanf("%d",&UserChoice)!=1){
        printf("Invalid input. Enter a valid number.\n");
        while(getchar()!='\n');
        return;
    }

    // Exit option
    if(UserChoice==4){
        printf("Exiting search...\n");
        return;
    }

    // Validate menu choice
    if (UserChoice < 1 || UserChoice > 3) {
        printf("Invalid choice. Please select 1 to 4.\n");
        return;
    }

    // Input and Validation
    retry=-1;
    while(retry==-1){
        printf("Enter Search Key:");
        scanf(" %49[^\n]",key);

        // Validate input based on choice
        switch(UserChoice){
            case 1:
                isvalid=validatename(key);
                break;
            case 2:
                isvalid=validatenumber(key);
                break;
            case 3:
                isvalid=validatemail(key);
                break;
        }

        // Handle retry attempts
        retry = attempt(isvalid);
    }

    // Exit if maximum attempts are reached
    if(retry==0){
        return;
    }

    // Reset match count before search
    Count=0;

    // Search and collect ALL matching records
    for (int i = 0; i < addressBook->contactCount; i++) {
        int match = 0;

        if (UserChoice == 1 &&
            strcmp(addressBook->contacts[i].name, key) == 0) {
            match = 1;
        }
        else if (UserChoice == 2 &&
                 strcmp(addressBook->contacts[i].phone, key) == 0) {
            match = 1;
        }
        else if (UserChoice == 3 &&
                 strcmp(addressBook->contacts[i].email, key) == 0) {
            match = 1;
        }

        if (match) {
            Index[Count++] = i;
        }
    }
    // Display a message if no matching contact exists
    if(Count==0){
        printf("No matching contact found\n");
        return;
    }

    // Display results using a serial number
    int serial=1;

    printf("\n%d matching contact(s) found.\n", Count);

    // Print table header
    printf("┌──────┬──────────────────────┬──────────────┬───────────────────────────┐\n");
    printf("│ ID   │ Name                 │ Mobile No.   │ Email ID                  │\n");
    printf("├──────┼──────────────────────┼──────────────┼───────────────────────────┤\n");

    // Display each matching contact using its stored index
    for (int i = 0; i < Count; i++) {
        printf("│ %-4d │ %-20s │ %-12s │ %-25s │\n",
               serial++,
               addressBook->contacts[Index[i]].name,
               addressBook->contacts[Index[i]].phone,
               addressBook->contacts[Index[i]].email);

        // Print separator between rows, or the bottom border for the final row
        if (i < Count - 1) {
            printf("├──────┼──────────────────────┼──────────────┼───────────────────────────┤\n");
        } else {
            printf("└──────┴──────────────────────┴──────────────┴───────────────────────────┘\n");
        }
    }
    printf("\n");
}


// Searches for a contact, validates the new value, and updates the selected field.
// Uses the search result index and serial number to identify the contact to edit.
void editContact(AddressBook *addressBook)
{
    /* Define the logic for Editcontact */
    // Perform search to get matching contacts
    searchContact(addressBook);

    // If no results found, exit
    if(Count==0){
        return;
    }
    int serialNo;

    // Ask user to choose which contact to edit
    printf("Enter the serial number to edit : ");

    if (scanf("%d",&serialNo) !=1){
        printf("Invalid input. Enter a valid number.\n");
        while(getchar()!='\n');
        return;
    }

    // Validate serial number
    if(serialNo<1 || serialNo>Count){
        printf("Error : Invalid serial number.\n");
        return;
    }
    int UserChoice;

    // Display edit options
    printf("Edit:\n");
    printf("1.Edit by Name\n");
    printf("2.Edit by Mobile Number\n");
    printf("3.Edit by Mail Id\n");
    printf("4.Exit\n");
    printf("Enter your choice: ");
    if (scanf("%d",&UserChoice)!=1){
        printf("Invalid input.Enter a valid number.\n");
        while(getchar()!='\n');
        return;
    }
    // Exit option
    if(UserChoice==4){
        printf("Exiting Edit\n");
        return;
    }

    // Validate menu choice
    if (UserChoice < 1 || UserChoice > 3) {
        printf("Error: Invalid choice. Select 1 to 4.\n");
        return;
    }


    char input[50];
    int retry,isvalid;
    
    // Validate the new value according to the selected field.
    // Check uniqueness for mobile numbers and email addresses.
    retry=-1;
    while(retry==-1){
        printf("Enter Edit value:");

        if (scanf(" %49[^\n]", input) != 1) {
            printf("Error: Invalid input.\n");
            return;
        }
        switch(UserChoice){
            case 1:
                isvalid=validatename(input);
                break;
            case 2:
                isvalid=validatenumber(input);
                // Ensure new number is unique
                if(isvalid){
                    isvalid=UniqueNumber(addressBook,input);
                }
                break;
            case 3:
                isvalid=validatemail(input);
                // Ensure new email is unique
                if(isvalid){
                    isvalid=UniqueMail(addressBook,input);
                }
                break;
        }
        retry = attempt(isvalid);
    }
    // Exit if max attempts reached
    if(retry==0){
        return;
    }
    // Update the selected contact field using its stored index.
    // Display a success message after updating the value.
    if(UserChoice==1){
        strcpy(addressBook->contacts[Index[serialNo-1]].name,input);
    }
    else if(UserChoice==2){
        strcpy(addressBook->contacts[Index[serialNo-1]].phone,input);
    }
    else if(UserChoice==3){
        strcpy(addressBook->contacts[Index[serialNo-1]].email,input);
    }
    printf("Contact Updated Successfully\n");
}


// Searches for a contact, asks for deletion confirmation, and removes it.
// Shifts subsequent contacts left and decreases the total contact count.
void deleteContact(AddressBook *addressBook)
{
    /* Define the logic for deletecontact */
    // Perform search to locate contact(s)
    searchContact(addressBook);

    // If no results found, exit
    if(Count==0){
        return;
    }
    int serialno;
    // Ask user to choose contact to delete
    printf("Enter the serial number to delete: ");

    if (scanf("%d",&serialno)!=1){
        printf("Invalid input. Enter a valid number.\n");
        while(getchar()!='\n');
        return;
    }
    // Validate serial number
    if(serialno<1 || serialno>Count){
        printf("Error : Invalid serial no.\n");
        return;
    }

    // Confirms if the user wants to delete the contact
    char confirm;
    printf("Confirm delete (y/n): ");
    scanf(" %c", &confirm);

    if(confirm!='y' && confirm!='Y'){
        printf("Deletion cancelled.\n");
        return;
    }

    // Get actual index from global array and shift contacts left
    for(int i=Index[serialno-1];i<addressBook->contactCount-1;i++){
        addressBook->contacts[i]=addressBook->contacts[i+1];
    }
    // Reduce total count
    addressBook->contactCount--;
    printf("Contact deleted successfully.\n");

}


// Rejects names that begin with a digit.
// Returns 1 for a valid name and 0 otherwise.
int validatename(char name[]){
    // Name must not start with a Digit
    if (isdigit(name[0])) {
        printf("Error: Name should not start with a digit.\n");
        return 0;
    }

    return 1;
}


// Manages three validation attempts using a static counter.
// Resets the counter after success or when the limit is reached.
int attempt(int isvalid){
    static int attempts = 3;
    if(isvalid){
        attempts = 3;
        return 1;
    }
    attempts--;
    if(attempts>=1){
        printf("Attempts left : %d\n",attempts);
        return -1;
    }
    else{
        printf("Maximum attempts reached.\n");
        attempts = 3;
        return 0;
    }
}


// Validates that the mobile number contains exactly 10 digits.
// Requires the first digit to be between 6 and 9.
int validatenumber(char number[])
{
    // Check that the phone number contains only digits
    for (int i = 0; number[i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)number[i]))
        {
            // Display a specific error message
            if (isalpha((unsigned char)number[i]))
                printf("Error: Alphabets are not allowed in phone number.\n");
            else
                printf("Error: Symbols are not allowed in phone number.\n");

            return 0;
        }
    }

    // Check that the phone number contains exactly 10 digits
    if (strlen(number) != 10)
    {
        printf("Error: Phone number must contain exactly 10 digits.\n");
        return 0;
    }

    // Check that the first digit is between 6 and 9
    if (number[0] < '6' || number[0] > '9')
    {
        printf("Error: First digit must be between 6 and 9.\n");
        return 0;
    }

    return 1;
}



// Validates email format and domain

int validatemail(char mail[])
{
    int len = strlen(mail);
    int atcount = 0;
    int atindex = -1;

    // 1. Email must start with an alphabet
    if (len == 0 || !isalpha((unsigned char)mail[0])) {
        printf("Error: Email must start with an alphabet.\n");
        return 0;
    }

    // 2. Check lowercase and allowed characters
    for (int i = 0; i < len; i++) {
        unsigned char ch = (unsigned char)mail[i];

        if (isupper(ch)) {
            printf("Error: Uppercase letters are not allowed.\n");
            return 0;
        }

        if (!(islower(ch) || isdigit(ch) ||
              mail[i] == '@' || mail[i] == '.')) {
            printf("Error: Invalid symbol in email ID.\n");
            return 0;
        }

        if (mail[i] == '@') {
            atcount++;
            atindex = i;
        }
    }

    // 3. Exactly one @
    if (atcount == 0) {
        printf("Error: Missing @ symbol.\n");
        return 0;
    }

    if (atcount > 1) {
        printf("Error: Multiple @ symbols are not allowed.\n");
        return 0;
    }

    // 4. Find the final dot
    int dotindex = -1;

    for (int i = atindex + 1; i < len; i++) {
        if (mail[i] == '.') {
            dotindex = i;
        }
    }

    if (dotindex == -1) {
        printf("Error: Missing dot after @.\n");
        return 0;
    }

    // 5. At least one character between @ and dot
    if (dotindex == atindex + 1) {
        printf("Error: Domain name is missing after @.\n");
        return 0;
    }

    // 6. Exactly 5 lowercase letters between @ and .com
    if ((dotindex - atindex - 1) > 5) {
        printf("Error: Maximum 5 characters are required between @ and .com.\n");
        return 0;
    }

    for (int i = atindex + 1; i < dotindex; i++) {
        if (!islower((unsigned char)mail[i])) {
            printf("Error: Domain must contain lowercase letters only.\n");
            return 0;
        }
    }

    // 7. Email must end with .com
    if (strcmp(mail + len - 4, ".com") != 0) {
        printf("Error: Email must end with .com; extra characters are not allowed.\n");
        return 0;
    }

    // 8. Check extension characters
    for (int i = dotindex + 1; i < len; i++) {
        if (!islower((unsigned char)mail[i]) &&
            !isdigit((unsigned char)mail[i])) {
            printf("Error: Extension must contain only lowercase letters or digits.\n");
            return 0;
        }
    }

    return 1;
}




// Checks whether the mobile number already exists.
// Returns 0 for a duplicate and 1 if the number is unique.
int UniqueNumber(AddressBook *addressBook, char number[]){
    for(int i=0;i<addressBook->contactCount;i++){
        // Compare with existing numbers
        if(strcmp(addressBook->contacts[i].phone,number)==0){
            printf("Error : Mobile number already exists.\n");
            return 0;
        }
    }
    return 1;
}


// Checks whether the email address already exists.
// Returns 0 for a duplicate and 1 if the email is unique.
int UniqueMail(AddressBook *addressBook,char mail[]){
    // Compare with existing emails
    for(int i=0;i<addressBook->contactCount;i++){
        if(strcmp(addressBook->contacts[i].email,mail)==0){
            printf("Error : Mail Id already exists.\n");
            return 0;
        }
    }
    return 1;
}