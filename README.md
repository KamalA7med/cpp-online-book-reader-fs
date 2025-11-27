# 📚 C++ Online Book Reader System (File Storage)

This project is a sophisticated command-line application developed in C++ that simulates a comprehensive online book reading system. It utilizes file system persistence (.txt files) to store user, admin, and book data. The architecture is built on *Object-Oriented Programming (OOP)* principles, featuring distinct classes for data models, managers, and user interfaces.

## ✨ Features

The system is structured around two main roles: *Admin* and *User*.

### 👤 Regular User Features (Users_Ui)
* *Authentication:* Secure *Log In* and *Sign Up*.
* *Book Acquisition:* *Buy New Book* (transaction logic implied by account balance field).
* *Reading Sessions:* *Read Book* feature with page navigation ([1] Next, [-1] Previous).
* *Progress Tracking:* The system saves the *Last Page* read and the *Last Open* date/time for each book.
* *Library Management:* *List My Books* and *Delete Book* from personal library.
* *Browsing:* *List System Books* (view all available titles).

### 👑 Administrator Features (Admin_Ui)
* *Book Management (CRUD):*
    * *Add New Book* (includes checking for existing titles).
    * *Delete Book* (removes the book from the system catalog and all users' private libraries).
* *User Management:* *Add New Admin* to the system.
* *Catalog View:* *List System Books*.

## 🛠 Project Structure and Classes

The codebase is highly modular, separating concerns into specific classes:

### 1. 📂 Core Utility (File_Manager)
A static class containing essential helper methods:
* getCurrentDateTime12HourFormat(): Returns current date/time in YYYY-MM-DD HH:MM AM/PM format.
* Get_User_Choice(): Handles safe numeric input for menu selections.
* Split(): Utility to parse file lines using a custom delimiter (#//#).
* *File I/O:* Read_Data_From_File, Write_Line_In_File, and Update_Data_In_File for persistence.

### 2. 📖 Data Models
| Class | Base Class | Description |
| :--- | :--- | :--- |
| Book | | Stores fundamental book data (Name, Author, Pages, Price). |
| User_Book_Version | Book | Inherits book data and adds user-specific tracking: *Last Page* read and *Last Open* date. |
| Pirson | | Base class for all users, stores basic credentials (Username, Password, Name). |
| Admin | Pirson | Represents a system administrator. |
| User | Pirson | Represents a regular client, stores *Account Balance* and a map of owned User_Book_Version objects. |

### 3. 💼 Manager Classes
These classes handle the application's business logic, managing collections of objects and file interaction.
* Admins_Manager: Manages the collection of Admin objects and their persistence (Admins.txt).
* Users_Manager: Manages User objects, handling login, sign-up, and updates to the *current user's* books and account balance (Users_File.txt, [Username].txt).
* Books_Manager: Manages the main catalog of Book objects (Books.txt).

### 4. 🖥 User Interface Classes
These classes manage the console menus and display logic.
* Admin_Ui: Provides the administrative menu and executes admin tasks.
* Users_Ui: Provides the regular user menu and executes client tasks (buy, read, list).
* Read_Books_Program: The main class that runs the application loop and handles the initial *Log In* / *Sign Up* prompt.

## 🚀 Getting Started

1.  *Environment:* Ensure you have a C++ compiler (g++, MSVC, etc.) installed.
2.  *Files:* The program relies on the presence of several .txt files in the execution directory for data storage:
    * Admins.txt
    * Users_File.txt
    * Books.txt
    * Individual user history files (e.g., mohamed.txt).
3.  *Compilation & Run:*
    bash
    g++ Read_Book.cpp -o reader_app
    ./reader_app
    
*Note:* Due to the direct file handling and manual memory management in the managers, this implementation demonstrates fundamental C++ resource handling techniques.
