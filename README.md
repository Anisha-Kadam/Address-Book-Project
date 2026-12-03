# 📒 Address Book – Contact Management System

## 📌 Project Overview

The **Address Book** is a menu-driven Contact Management System developed using the C programming language. It allows users to efficiently manage contact information by performing operations such as creating, searching, editing, deleting, and sorting contacts.

The application uses **structures and arrays** to organize contact details and **file handling** to store and retrieve contact records from a CSV file, ensuring that contact information is preserved between program executions.

## 🎯 Project Objectives

- To understand and implement structures and arrays in C.
- To perform CRUD (Create, Read, Update, Delete) operations.
- To implement input validation and duplicate detection.
- To understand file handling for persistent data storage.
- To develop a menu-driven application using modular programming.

## ✨ Features

- **Create Contact:** Add new contacts with name, phone number, and email ID.
- **Search Contact:** Search for contacts using name, phone number, or email ID.
- **Edit Contact:** Modify existing contact details.
- **Delete Contact:** Remove selected contacts with user confirmation.
- **List Contacts:** Display contacts sorted by name, phone number, or email ID.
- **Input Validation:** Validate names, phone numbers, and email addresses.
- **Duplicate Detection:** Prevent duplicate phone numbers and email IDs while creating contacts.
- **Data Persistence:** Save contact information in a CSV file and retrieve it when the application starts.
- **Capacity Management:** Support storage of up to 100 contacts.

## 🛠️ Technologies & Concepts Used

- **Programming Language:** C
- **Data Structures:** Structures and Arrays
- **String Handling:** String manipulation and comparison
- **File Handling:** File operations using `fopen()`, `fprintf()`, `fscanf()`, and `fclose()`
- **Algorithms:** Bubble Sort and Linear Search
- **Modular Programming:** User-defined functions and header files

## ⚙️ Project Structure

```text
Address-Book/
│
├── main.c          # Main function and menu-driven interface
├── contact.c       # Contact operations, validation, search and sorting
├── contact.h       # Contact structures and function declarations
├── file.c          # CSV file handling operations
├── file.h          # File handling function declarations
├── contact.csv     # Stores contact records
├── makefile        # Build automation
└── README.md       # Project documentation
```

## 🖥️ Application Menu

```text
====================================================
                    ADDRESS BOOK
              Contact Management System
====================================================

                 ADDRESS BOOK MENU

1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Save contacts
7. Exit

-----------------------------------------------------
Enter your choice:
```

## 💡 Key Learning Outcomes

- Gained practical experience in implementing structures and arrays to manage records.
- Learned to validate user inputs and handle duplicate records.
- Gained hands-on experience in file handling to store and retrieve contact information.
- Understood how to divide a project into multiple source files and header files.

## ⚠️ Challenges Faced

- Faced challenges in implementing file handling to store and retrieve contact records, which were addressed by understanding file operations and CSV data management.
- Faced difficulties in implementing validation conditions for names, phone numbers, and email IDs, which were resolved through character-by-character checking and logical conditions.
- Encountered challenges in maintaining complete contact records while sorting, which were handled by swapping entire structure elements instead of individual fields.

## 👩‍💻 Author

**Anisha Anil Kadam**

B.Tech – Electronics and Telecommunication Engineering

[GitHub](https://github.com/Anisha-Kadam) | [LinkedIn](https://www.linkedin.com/in/anisha-kadam-357824244/)

---
