Address Book Management System

📌 Project Overview

The Address Book Management System is a menu-driven application developed using C programming. It allows users to manage contact information efficiently through basic CRUD (Create, Read, Update, Delete) operations.
The application supports adding, searching, editing, deleting, and displaying contacts. It also provides file handling functionality to save contact details permanently and retrieve them when the application starts again.


✨ Features

Create Contact: Add new contacts with name, mobile number, and email address.
Search Contact: Search contacts using name, mobile number, or email ID.
Edit Contact: Update existing contact information.
Delete Contact: Delete selected contacts with confirmation.
List Contacts: Display all stored contacts in a formatted table.
Input Validation: Validate names, mobile numbers, and email addresses.
Duplicate Prevention: Prevent duplicate mobile numbers and email addresses.
Attempt Management: Allow up to three attempts for invalid inputs.
File Handling: Save contacts to a file and load them when the application starts.
Exit Options: Save and exit or exit without saving.

🛠️ Technologies Used

Programming Language: C
Concepts Used:

Structures
Pointers
Functions
Arrays
Strings
File Handling
String Manipulation
Input Validation
Standard C Libraries



📂 Project Structure
Address-Book/

│

├── main.c

├── contact.c

├── contact.h

├── file.c

├── file.h

└── README.md

⚙️ How to Compile and Run
1. Clone the Repository
git clone <repository-url>

2. Navigate to the Project Directory
cd Address-Book

3. Compile the Program
gcc main.c contact.c file.c -o addressbook

4. Run the Application
./addressbook

📋 Application Menu
Address Book Menu:
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Save and Exit
7. Exit without saving

Enter your choice:

🔍 Input Validation Rules
Name Validation

Name should not start with a digit.

Mobile Number Validation

Must contain exactly 10 digits.
Must start with a digit between 6 and 9.
Alphabets and special characters are not allowed.
Duplicate mobile numbers are not allowed.

Email Validation

Must start with a lowercase alphabet.
Uppercase letters are not allowed.
Exactly one @ symbol is required.
Must contain a domain name after @.
Domain must contain a maximum of 5 lowercase letters.
Email must end with .com.
Duplicate email addresses are not allowed.

💾 File Handling
The application uses file handling to provide data persistence.

Existing contacts are loaded when the application starts.
Contact details are saved when the user selects Save and Exit.
Changes made during the current session are not saved when the user selects Exit without saving.

🎯 Learning Outcomes
Through this project, I gained practical experience in:

Implementing CRUD operations using C.
Working with structures and pointers.
Managing strings and character arrays.
Implementing input validation techniques.
Using file handling for permanent data storage.
Organizing a C project using multiple source and header files.
Developing menu-driven applications.

👨‍💻 Author
Anoop N P
Roll Number: 26022_309
Project: Address Book Management System

