<<<<<<< HEAD
<img src="assets/banner/banner.svg" width="100%" alt="Address Book Management System, a menu-driven contact manager written in C. Animated banner cycling through three short lines about the project.">
=======
Address Book Management System

📌 Project Overview

The Address Book Management System is a menu-driven application developed using C programming. It allows users to manage contact information efficiently through basic CRUD (Create, Read, Update, Delete) operations.
The application supports adding, searching, editing, deleting, and displaying contacts. It also provides file handling functionality to save contact details permanently and retrieve them when the application starts again.


✨ Features
>>>>>>> 56decf7f195bda00f57d534962cb858e93e7b45b

<p align="center">
  <a href="https://github.com/anoopnp/Address-Book">Source code</a>
  &nbsp;&bull;&nbsp;
  <a href="#compile-and-run">Compile and run</a>
  &nbsp;&bull;&nbsp;
  <a href="https://github.com/anoopnp">Author</a>
</p>

<img src="assets/dividers/divider.svg" width="100%" alt="">

## Overview

The Address Book Management System is a menu-driven application written in C that manages contact information through create, read, update and delete operations. Contacts are stored in a file, so they persist between runs and are loaded again when the application starts.

<img src="assets/terminal/menu-demo.svg" width="100%" alt="Terminal window running ./addressbook, which prints the Address Book menu with seven options and waits for a choice.">

<details>
<summary>View the simplified program flow of main.c</summary>

<<<<<<< HEAD
```c
#include <stdio.h>
#include "contact.h"
#include "file.h"
=======
📂 Project Structure
Address-Book/

│

├── main.c

├── contact.c

├── contact.h

├── file.c

├── file.h

└── README.md
>>>>>>> 56decf7f195bda00f57d534962cb858e93e7b45b

int main(void)
{
    AddressBook book;
    int choice;

    init_address_book(&book);
    load_contacts(&book);            /* read saved contacts from the file */

    while (1) {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Save and Exit\n");
        printf("7. Exit without saving\n");
        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n') { }
            continue;
        }

        switch (choice) {
        case 1: create_contact(&book); break;
        case 2: search_contact(&book); break;
        case 3: edit_contact(&book);   break;
        case 4: delete_contact(&book); break;
        case 5: list_contacts(&book);  break;
        case 6: save_contacts(&book);  return 0;
        case 7: return 0;
        default: printf("Invalid choice. Try again.\n");
        }
    }
}
```

</details>

<img src="assets/dividers/divider.svg" width="100%" alt="">

## Features

<img src="assets/features/features.svg" width="100%" alt="Ten features: create, search, edit and delete contacts, list contacts, input validation, duplicate prevention, attempt management, file handling and exit options.">

<img src="assets/dividers/divider.svg" width="100%" alt="">

## Technologies

<img src="assets/tech/tech-stack.svg" width="100%" alt="Technologies used. Language and build: C, GCC, Standard C Libraries, Multi-file project. Core concepts: Structures, Pointers, Functions, Arrays. Data handling: Strings, String Manipulation, File Handling, Input Validation.">

<img src="assets/dividers/divider.svg" width="100%" alt="">

## Input validation

<img src="assets/validation/validation.svg" width="100%" alt="Input validation rules. Name must not start with a digit. Mobile number must have exactly 10 digits starting with 6 to 9, with no duplicates. Email must start with a lowercase letter, have exactly one at sign, a domain of up to 5 lowercase letters, end with .com and have no duplicates.">

<img src="assets/dividers/divider.svg" width="100%" alt="">

## Project structure

<img src="assets/structure/project-structure.svg" width="100%" alt="Project structure of Address-Book: main.c, contact.c, contact.h, file.c, file.h and README.md.">

<img src="assets/dividers/divider.svg" width="100%" alt="">

## File handling

<img src="assets/flow/data-flow.svg" width="100%" alt="Program flow. Start, load contacts from file, menu loop for options 1 to 5, then either Save and Exit which writes all contacts to the file, or Exit without saving which discards changes from the session.">

Existing contacts are loaded when the application starts. Contact details are written to the file only when the user selects **Save and Exit**. Changes made during the current session are discarded when the user selects **Exit without saving**.

## Compile and run

```bash
git clone https://github.com/anoopnp/Address-Book.git
cd Address-Book
gcc main.c contact.c file.c -o addressbook
./addressbook
```

<img src="assets/dividers/divider.svg" width="100%" alt="">

## Learning outcomes

<img src="assets/outcomes/learning-outcomes.svg" width="100%" alt="Learning outcomes: CRUD operations in C, structures and pointers, strings and character arrays, input validation, file handling, multi-file C projects and menu-driven applications.">

<img src="assets/dividers/divider.svg" width="100%" alt="">

<a href="https://github.com/anoopnp">
  <img src="assets/footer/author.svg" width="100%" alt="Built by Anoop N P, Roll Number 26022_309. Address Book Management System.">
</a>
