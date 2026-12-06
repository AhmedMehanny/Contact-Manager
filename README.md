# 📇 Contact Manager Application

A C++-based Contact Management System designed to efficiently store, organize, search, update, and manage personal and professional contact information using multiple data structures.

The project combines **Hash Tables, Binary Search Trees (BST), and Doubly Linked Lists** into a hybrid architecture to provide efficient contact retrieval and alphabetical organization.

---

## 🚀 Project Overview

The Contact Manager Application provides a simple menu-driven interface for managing contacts. Each contact contains:

- **Name**
- **Phone Number**
- **Email Address**

The system uses multiple interconnected data structures, with each contact stored only once in memory and referenced by the different structures.

This design demonstrates the practical application of data structures, dynamic memory allocation, pointers, searching, sorting, and file handling in C++.

## ✨ Key Features

### Contact Management
- **Add Contact:** Create new contacts with name, phone number, and email.
- **Update Contact:** Modify existing contact information.
- **Delete Contact:** Remove contacts from the system and all associated data structures.
- **Duplicate Prevention:** Prevent adding contacts with an existing phone number.

### Search Operations
- **Search by Phone:** Retrieve contact information using an exact phone number.
- **Search by Name:** Find all contacts matching an exact name, including multiple contacts with the same name.

### Contact Organization
- **Alphabetical Display:** Display all contacts in ascending alphabetical order (A–Z).
- **Case-Insensitive Name Comparison:** Sort and search names without distinguishing between uppercase and lowercase letters.

### Data Persistence
- **Save Contacts:** Store contact information in a local text file.
- **Load Contacts:** Automatically restore saved contacts when the application starts.
- **Automatic Synchronization:** Keep all data structures synchronized whenever contacts are added, updated, or deleted.

### Bonus Features
- **Undo Stack:** Reverse the last ADD or DELETE using a `std::stack` (O(1) push/pop).
- **Recently Viewed:** Doubly linked list tracking the last 5 contacts found by search.
- **Trie Prefix Search:** Real-time name autocomplete (e.g. "Al" returns "Ali Ibrahim", "Aliaa", "Aly Ahmed").

---

## 🏗️ System Architecture

The application follows a hybrid data structure design consisting of three main components.

### 1. Hash Table — Phone Number Lookup

**Implementation:** `unordered_map<string, Contact*>`

The Hash Table provides fast access to contacts using their phone numbers.

- Stores phone numbers as keys.
- Stores pointers to existing Contact objects as values.
- Prevents duplicate phone numbers.
- Supports efficient insertion, searching, and deletion.

**Average Time Complexity:** O(1)

### 2. Binary Search Tree (BST) — Name Search

**Implementation:** `BST`

The Binary Search Tree organizes contacts based on their names.

- Uses lowercase names as search keys.
- Supports exact name searching.
- Handles multiple contacts with identical names using a vector of contact pointers.
- Supports insertion and deletion while maintaining the BST ordering property.

**Average Time Complexity:** O(log N) for tree traversal.

*Note: The implemented BST is not self-balancing, so its worst-case search complexity is O(N).*

### 3. Doubly Linked List — Alphabetical Display

**Implementation:** `DoublyLinkedList`

The Doubly Linked List maintains contacts in alphabetical order.

- Each node contains pointers to the previous and next contacts.
- Contacts are inserted in their correct alphabetical positions.
- Supports efficient node unlinking when a contact is deleted.
- Allows sequential traversal to display all contacts in A–Z order.
- Repositions contacts automatically when their names are updated.

**Display Time Complexity:** O(N)

---

## 🔗 Hybrid Architecture Design

Each `Contact` object is dynamically allocated only once.

The three data structures store pointers to the same contact object rather than creating duplicate contact records.

This approach provides:

- Reduced memory duplication.
- Consistent contact information across all structures.
- Efficient synchronization during updates and deletions.
- Centralized contact ownership and memory management.

---

## 📊 Time Complexity Analysis

Let N represent the total number of contacts.

| Operation | Data Structure | Average Complexity |
|---|---|---|
| Add Contact | Hash Table + BST + DLL | O(N) |
| Search by Phone | Hash Table | O(1) |
| Search by Name | BST | O(log N + K) |
| Delete Contact | Hash Table + BST + DLL | O(log N + K) |
| Display All | Doubly Linked List | O(N) |
| Update Contact | Combined Structures | O(N) |
| Save to File | Doubly Linked List | O(N) |
| Load from File | Combined Structures | O(N²) |
| Search by Name Prefix | Trie | O(L + S) |
| Undo (ADD / DELETE) | Stack + all structures | O(log N) / O(N) |

**Notes:**
- K represents the number of contacts sharing the same name.
- S represents the number of trie nodes below a given prefix.
- L represents the length of a name or prefix.
- The BST is an ordinary, non-self-balancing Binary Search Tree.
- Hash Table operations have O(N) worst-case complexity.
- The alphabetical insertion operation in the Doubly Linked List takes O(N).
- Loading N contacts can take O(N²) in the worst case because each contact is inserted into the sorted linked list.

**Space Complexity:** O(N), as each contact is stored once and indexed using pointers in the three data structures.

---

## 🛠️ Technologies Used

- **Programming Language:** C++
- **Data Structures:**
  - Hash Table (`unordered_map`)
  - Binary Search Tree (BST)
  - Doubly Linked List
  - Trie (Prefix Tree)
  - Stack (`std::stack`) for Undo
- **Standard Libraries:**
  - `<iostream>`
  - `<fstream>`
  - `<sstream>`
  - `<string>`
  - `<vector>`
  - `<unordered_map>`
  - `<algorithm>`
  - `<cctype>`
  - `<stack>`
  - `<map>`

---

## ⚙️ Installation & Setup

### Prerequisites

- A C++ compiler supporting C++11 or later.
- GCC / MinGW or another compatible C++ compiler.
- A terminal or C++ IDE (Visual Studio, CLion, VS Code, etc.).

### 1. Clone the Repository

```bash
git clone https://github.com/AhmedMehanny/Contact-Manager.git
```

### 2. Navigate to the Project Directory

```bash
cd Contact-Manager
```

### 3. Compile the Application

Compile the source file:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Wshadow contactmanager.cpp -o contact_manager
```

### 4. Run the Application

**Windows:**

```bash
contact_manager.exe
```

**Linux / macOS:**

```bash
./contact_manager
```

---

## 💻 Application Menu

The application provides the following interactive menu:

```text

1. Add Contact
2. Search by Phone
3. Search by Name
4. Update Contact
5. Delete Contact
6. Display All (A-Z)
7. Undo Last Action
8. Recently Viewed
9. Search by Name Prefix
10. Exit
Choice:
```

### Example Output

```text
[Success] Contact 'Ahmed Mohamed' added.

[Success] Contact 'Omar Ali' added.

=== All Contacts (A-Z) ===
Ahmed Mohamed | 01012345678 | ahmed@example.com
Omar Ali | 01112345678 | omar@example.com
==========================
```

---

## 💾 File Persistence

The application uses C++ file streams (`fstream`) to maintain contact information between application sessions.

- Contacts are saved in `contacts.txt`.
- Existing contacts are loaded automatically when the program starts.
- Changes are saved after successful add, update, and delete operations.
- The application also saves the data when exiting.
- File format: one contact per line as `name|phone|email`.
- The `|` character is not allowed in any field.

---

## 🧠 Memory Management

Proper memory management is an essential part of this project.

The application uses dynamic memory allocation and pointers to avoid storing duplicate contact objects.

- Contacts are dynamically allocated using `new`.
- The Doubly Linked List owns the Contact objects.
- The Hash Table, BST, Trie, and Recently Viewed list maintain non-owning pointers.
- Deleted contacts are removed from all indexes (hash, BST, trie, recent list) before their memory is released.
- Destructors clean up dynamically allocated memory when the application terminates.

---

## 🔮 Future Improvements

Potential extensions to enhance the application include:

- **Balanced BST:** Replace the ordinary BST with an AVL Tree or Red-Black Tree to guarantee O(log N) search complexity.
- **Improved Input Validation:** Add stronger validation for phone numbers and email addresses.
- **Enhanced User Interface:** Develop a graphical interface for a more user-friendly experience.

---

## 🎓 Academic Project

This project was developed as part of a **Data Structures course** to demonstrate the practical implementation and integration of fundamental data structures in C++.

The main objective is to understand how different data structures can work together to solve a real-world problem while maintaining efficient operations, proper memory management, and data consistency.

**Project:** Contact Manager Application  
**Course:** Data Structures  
**Language:** C++  
**Repository:** [Contact Manager – GitHub](https://github.com/AhmedMehanny/Contact-Manager)

---

*Built with C++ and Data Structures.*
