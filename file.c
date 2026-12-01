#include <stdio.h>
#include "file.h"

// Saves the contact count and all contact details to contacts.txt.
// Stores each contact in CSV format for future use.
void saveContactsToFile(AddressBook *addressBook) {
    FILE *fp = fopen("contacts.txt","w");

    // Check if file opened successfully
    if(fp==NULL){
        printf("Error opening file\n");
        return;
    }

    // Write number of contacts
    fprintf(fp,"#%d\n",addressBook->contactCount);

    // Write each contact in CSV format
    for(int i=0;i<addressBook->contactCount;i++){
        fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    // Close file
    fclose(fp);
}


// Loads saved contacts from contacts.txt into the AddressBook.
// If the file is missing or the count is invalid, starts with zero contacts.
void loadContactsFromFile(AddressBook *addressBook) {
    // Open file in read mode
    FILE *fp = fopen("contacts.txt","r");

    // If file does not exist → start fresh
    if(fp==NULL){
        addressBook->contactCount=0;
        return;
    }

    // Read contact count safely
    if (fscanf(fp,"#%d\n",&addressBook->contactCount) != 1) {
        addressBook->contactCount = 0;
        fclose(fp);
        return;
    }

    // Read each contact
    for(int i=0;i<addressBook->contactCount;i++){
        fscanf(fp,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    // Close file
    fclose(fp);
}