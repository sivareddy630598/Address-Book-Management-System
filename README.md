
📒 Address Book Management System

A console-based Address Book Management System implemented in C.

This project provides a simple, interactive, and menu-driven interface to store, manage, and retrieve contact information.

It supports persistent storage, so all contacts are saved to a file (data.txt) and can be loaded back on the next program run.

✨ Features

✏️ Add New Contact

   -> Input validation for Name, Mobile Number, and Mail ID

  -> Prevents duplicate entries (mobile & email must be unique)

  -> Multiple contacts can be added in a single session

✏️ List Contacts

   -> Displays all contacts in a well-formatted table

   -> Contacts are sorted alphabetically by name

✏️ Search Contacts

  Search by:

          Name (case-insensitive, supports multiple matches)
          Mobile Number
          Mail ID

-> Displays matching contact(s) with details

✏️ Edit Contacts

   -> Update name, mobile number, email, or all fields

   -> Input validation ensures correctness

✏️ Delete Contacts

   -> Remove a contact with confirmation

   -> Supports deleting multiple contacts in one session

✏️ Save & Load

   -> Automatically saves contacts to data.txt

   -> Loads data when program starts

   -> Ensures persistent storage

📂 Project Structure

          address-book-management-system/
          │
          ├── contact.c        # Core logic (add, search, edit, delete, validate)
          ├── contact.h        # Struct definitions & function prototypes
          ├── main.c           # Menu-driven main program
          ├── data.txt         # Persistent storage for contacts
          ├── README.md        # Project documentation
          ├── .gitignore       # Ignore build files
          └── LICENSE          # License file

🛠️ Validation Rules

   📌 Name

      Must start with an alphabet
      Can only contain alphabets and spaces

  📌 Mobile Number

    Exactly 10 digits
    Only numbers allowed
    Must be unique

  📌 Mail ID

    Exactly one @ symbol
    At least 5 characters before @
    Starts with a lowercase letterCannot end with .
    Must be unique

📖 Usage Guide

  📌 Run the program

   -> Choose from the menu options:

      1. Add Contact

      2. List Contacts

      3. Search Contacts

      4. Edit Contact

      5. Delete Contact

      6. Save & Exit

Follow the input prompts

All data will be stored in data.txt

🧪 Sample Output

+------+--------------------+-----------------------------+--------------+

| No.  | Name               | Mail_ID                     | Mobile       |

+------+--------------------+-----------------------------+--------------+

| 1    | Siva Prasad Reddy  | siva123@gmail.com           | 9876543210   |

| 2    | John Doe           | john.doe@example.com        | 9123456780   |

+------+--------------------+-----------------------------+--------------+

