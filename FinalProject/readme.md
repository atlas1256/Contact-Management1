

```markdown
# Contact Manager (C++)

A simple **Contact Manager application** built in C++ that allows users to manage contacts using a linked list.  
The program supports adding, deleting, searching, updating, displaying, reversing, saving, and loading contacts.

---

## 🚀 Features
- Add new contacts:
  - At the beginning
  - At the middle (specific position)
  - At the end
- Delete contacts by name
- Search for a contact by name
- Update existing contact details
- Display all saved contacts
- Reverse the contact list
- Save contacts to file
- Load contacts from file
- Automatic memory cleanup when program exits

---

## 🛠️ Technologies Used
- **Language:** C++
- **Concepts:** Structs, Classes, Linked Lists, Dynamic Memory Allocation, File I/O

---

## 📂 Project Structure
```
ContactManager.cpp   # Main source code
README.md            # Documentation
contacts.txt         # Saved contacts file
```

---

## ⚙️ How It Works
- Contacts are stored in a **singly linked list**.
- Each contact contains:
  - Name
  - Phone (validated by country code & length)
  - Email
  - Address
- The `ContactManager` class provides methods to:
  - `addContactAtBeginning()`
  - `addContactAtMiddle()`
  - `addContactAtEnd()`
  - `deleteContact()`
  - `searchContact()`
  - `updateContact()`
  - `displayContacts()`
  - `reverseContacts()`
  - `saveContactsToFile()`
  - `loadContactsFromFile()`

---

## ▶️ Usage

### Compile:
```bash
g++ ContactManager.cpp -o ContactManager
```

### Run:
```bash
./ContactManager
```

### Menu Options:
```
========== CONTACT MANAGER ==========
1. Add Contact at Beginning
2. Add Contact at Middle
3. Add Contact at End
4. Delete Contact
5. Search Contact
6. Update Contact
7. Display Contacts
8. Reverse Contacts
9. Save Contacts
10. Exit
```

---

## 📖 Example

**Adding a Contact at Beginning:**
```
Enter Name: Fitsum
Enter Country (Ethiopia/Canada/America/France/Brazil/China): Ethiopia
Enter Phone Number (9 digits only): 913816481
Enter Email: tsebay@gmail.com
Enter Address: ddu56
Contact added successfully!
```

**Searching a Contact:**
```
Enter Name to Search: Fitsum
Contact Found!
------------------------
Name: Fitsum
Phone: +251913816481
Email: tsebay@gmail.com
Address: ddu56
------------------------
```

**Displaying Contacts:**
```
===== CONTACT LIST =====
Name: Fitsum
Phone: +251913816481
Email: tsebay@gmail.com
Address: ddu56
------------------------
```

---

## 📝 Notes
- Input uses `cin`, so spaces in names/addresses are not supported.
- Phone numbers are validated by **country code and length**.
- Traversal (reverse) flips the list; running it again restores the original order.
- Ensure proper input format to avoid unexpected behavior.

---

## 📜 License
Released under the **MIT License**. Free to use, modify, and distribute.

---

## 👩‍💻 Authors
Developed by:
- Feven Habtamu  
- Fikraddis Adisu  
- Fitsum Amare  
- Yeabkal Yibzawork
```

---
# Contact-Management-System
# Contact-System
