#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <cctype>

using namespace std;

// ================= CONTACT STRUCT =================
struct Contact {
    string name;
    string phone;
    string email;
    string address;
    Contact* next;
};

// ================= CONTACT MANAGER CLASS =================
class ContactManager {
private:
    Contact* head;

    // Validate phone number
    bool isValidPhone(const string& phone) {
        for (char c : phone) {
            if (!isdigit(c)) {
                return false;
            }
        }
        return true;
    }

    // Country information structure
    struct CountryInfo {
        string code;
        int length;
    };

    // Get country code and phone length
    CountryInfo getCountryInfo(const string& country) {
        if (country == "Ethiopia")
            return {"+251", 9};
        else if (country == "Canada")
            return {"+1", 10};
        else if (country == "America")
            return {"+1", 10};
        else if (country == "France")
            return {"+33", 9};
        else if (country == "Brazil")
            return {"+55", 11};
        else if (country == "China")
            return {"+86", 11};
        else
            return {"", -1};
    }

    // Get validated phone number
    string getValidatedPhone() {
        string country;

        cout << "Enter Country (Ethiopia/Canada/America/France/Brazil/China): ";
        cin >> country;

        CountryInfo info = getCountryInfo(country);

        if (info.code == "") {
            cout << "Invalid country name!\n";
            return "";
        }

        string phone;

        do {
            cout << "Enter Phone Number (" << info.length
                 << " digits only): ";
            cin >> phone;

            if (!isValidPhone(phone)) {
                cout << "Phone must contain digits only!\n";
            }
            else if ((int)phone.length() != info.length) {
                cout << "Invalid length!\n";
            }

        } while (!isValidPhone(phone) ||
                 (int)phone.length() != info.length);

        return info.code + phone;
    }

public:
    // Constructor
    ContactManager() {
        head = NULL;
    }

    // ================= LOAD CONTACTS =================
    void loadContactsFromFile(const string& filename) {
        ifstream inFile(filename);

        if (!inFile) {
            cout << "No previous contacts found.\n";
            return;
        }

        string line;

        while (getline(inFile, line)) {
            stringstream ss(line);

            Contact* newContact = new Contact();

            getline(ss, newContact->name, ',');
            getline(ss, newContact->phone, ',');
            getline(ss, newContact->email, ',');
            getline(ss, newContact->address, ',');

            newContact->next = NULL;

            if (head == NULL) {
                head = newContact;
            } else {
                Contact* temp = head;

                while (temp->next != NULL) {
                    temp = temp->next;
                }

                temp->next = newContact;
            }
        }

        inFile.close();

        cout << "Contacts loaded successfully!\n";
    }

    // ================= SAVE CONTACTS =================
    void saveContactsToFile(const string& filename) {
        ofstream outFile(filename);

        if (!outFile) {
            cout << "Error opening file!\n";
            return;
        }

        Contact* current = head;

        while (current != NULL) {
            outFile << current->name << ","
                    << current->phone << ","
                    << current->email << ","
                    << current->address << endl;

            current = current->next;
        }

        outFile.close();

        cout << "Contacts saved successfully!\n";
    }

    // ================= ADD AT BEGINNING =================
    void addContactAtBeginning() {
        Contact* newContact = new Contact();

        cout << "Enter Name: ";
        cin >> newContact->name;

        newContact->phone = getValidatedPhone();

        if (newContact->phone == "") {
            delete newContact;
            return;
        }

        cout << "Enter Email: ";
        cin >> newContact->email;

        cout << "Enter Address: ";
        cin >> newContact->address;

        newContact->next = head;
        head = newContact;

        cout << "Contact added successfully!\n";
    }

    // ================= ADD AT END =================
    void addContactAtEnd() {
        Contact* newContact = new Contact();

        cout << "Enter Name: ";
        cin >> newContact->name;

        newContact->phone = getValidatedPhone();

        if (newContact->phone == "") {
            delete newContact;
            return;
        }

        cout << "Enter Email: ";
        cin >> newContact->email;

        cout << "Enter Address: ";
        cin >> newContact->address;

        newContact->next = NULL;

        if (head == NULL) {
            head = newContact;
        } else {
            Contact* temp = head;

            while (temp->next != NULL) {
                temp = temp->next;
            }

            temp->next = newContact;
        }

        cout << "Contact added successfully!\n";
    }

    // ================= ADD AT MIDDLE =================
    void addContactAtMiddle(int position) {

        if (position <= 1) {
            addContactAtBeginning();
            return;
        }

        Contact* newContact = new Contact();

        cout << "Enter Name: ";
        cin >> newContact->name;

        newContact->phone = getValidatedPhone();

        if (newContact->phone == "") {
            delete newContact;
            return;
        }

        cout << "Enter Email: ";
        cin >> newContact->email;

        cout << "Enter Address: ";
        cin >> newContact->address;

        Contact* temp = head;

        for (int i = 1; temp != NULL && i < position - 1; i++) {
            temp = temp->next;
        }

        if (temp == NULL) {
            cout << "Position out of range!\n";
            delete newContact;
            return;
        }

        newContact->next = temp->next;
        temp->next = newContact;

        cout << "Contact added successfully!\n";
    }

    // ================= SEARCH CONTACT =================
    void searchContact() {
        string name;

        cout << "Enter Name to Search: ";
        cin >> name;

        Contact* current = head;

        while (current != NULL) {

            if (current->name == name) {

                cout << "\nContact Found!\n";
                cout << "------------------------\n";

                cout << "Name: " << current->name << endl;
                cout << "Phone: " << current->phone << endl;
                cout << "Email: " << current->email << endl;
                cout << "Address: " << current->address << endl;

                cout << "------------------------\n";

                return;
            }

            current = current->next;
        }

        cout << "Contact not found!\n";
    }

    // ================= UPDATE CONTACT =================
    void updateContact() {

        string name;

        cout << "Enter Name to Update: ";
        cin >> name;

        Contact* current = head;

        while (current != NULL) {

            if (current->name == name) {

                cout << "\nEnter New Details\n";

                current->phone = getValidatedPhone();

                if (current->phone == "") {
                    return;
                }

                cout << "Enter New Email: ";
                cin >> current->email;

                cout << "Enter New Address: ";
                cin >> current->address;

                cout << "Contact updated successfully!\n";

                return;
            }

            current = current->next;
        }

        cout << "Contact not found!\n";
    }

    // ================= DELETE CONTACT =================
    void deleteContact() {

        string name;

        cout << "Enter Name to Delete: ";
        cin >> name;

        Contact* temp = head;
        Contact* prev = NULL;

        while (temp != NULL && temp->name != name) {
            prev = temp;
            temp = temp->next;
        }

        if (temp == NULL) {
            cout << "Contact not found!\n";
            return;
        }

        if (prev == NULL) {
            head = temp->next;
        } else {
            prev->next = temp->next;
        }

        delete temp;

        cout << "Contact deleted successfully!\n";
    }

    // ================= DISPLAY CONTACTS =================
    void displayContacts() {

        if (head == NULL) {
            cout << "No contacts available.\n";
            return;
        }

        Contact* current = head;

        cout << "\n===== CONTACT LIST =====\n";

        while (current != NULL) {

            cout << "Name: " << current->name << endl;
            cout << "Phone: " << current->phone << endl;
            cout << "Email: " << current->email << endl;
            cout << "Address: " << current->address << endl;

            cout << "--------------------------\n";

            current = current->next;
        }
    }

    // ================= REVERSE CONTACTS =================
    void reverseContacts() {

        Contact* prev = NULL;
        Contact* current = head;
        Contact* next = NULL;

        while (current != NULL) {

            next = current->next;
            current->next = prev;

            prev = current;
            current = next;
        }

        head = prev;

        cout << "Contacts reversed successfully!\n";
    }

    // ================= DESTRUCTOR =================
    ~ContactManager() {

        while (head != NULL) {

            Contact* temp = head;

            head = head->next;

            delete temp;
        }
    }
};

// ================= MAIN FUNCTION =================
int main() {

    ContactManager manager;

    manager.loadContactsFromFile("contacts.txt");

    int choice;

    do {

        cout << "\n========== CONTACT MANAGER ==========\n";

        cout << "1. Add Contact at Beginning\n";
        cout << "2. Add Contact at Middle\n";
        cout << "3. Add Contact at End\n";
        cout << "4. Delete Contact\n";
        cout << "5. Search Contact\n";
        cout << "6. Update Contact\n";
        cout << "7. Display Contacts\n";
        cout << "8. Reverse Contacts\n";
        cout << "9. Save Contacts\n";
        cout << "10. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            manager.addContactAtBeginning();
            break;

        case 2: {
            int pos;

            cout << "Enter Position: ";
            cin >> pos;

            manager.addContactAtMiddle(pos);

            break;
        }

        case 3:
            manager.addContactAtEnd();
            break;

        case 4:
            manager.deleteContact();
            break;

        case 5:
            manager.searchContact();
            break;

        case 6:
            manager.updateContact();
            break;

        case 7:
            manager.displayContacts();
            break;

        case 8:
            manager.reverseContacts();
            break;

        case 9:
            manager.saveContactsToFile("contacts.txt");
            break;

        case 10:
            manager.saveContactsToFile("contacts.txt");
            cout << "Exiting program...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 10);

    return 0;
}
