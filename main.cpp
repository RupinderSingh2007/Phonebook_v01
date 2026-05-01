#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <sstream>
#include <cctype>

using namespace std;

string toLowerCase(string text) {
    transform(text.begin(), text.end(), text.begin(),
              [](unsigned char c) { return tolower(c); });
    return text;
}

bool isValidEmail(const string& email) {
    return email.find('@') != string::npos && email.find('.') != string::npos;
}

bool isValidPhone(const string& phone) {
    if (phone.empty()) return false;

    for (char c : phone) {
        if (!isdigit(c) && c != '+' && c != ' ' && c != '-') {
            return false;
        }
    }
    return true;
}

string getInput(const string& prompt) {
    string input;
    cout << prompt;
    getline(cin, input);
    return input;
}

class Contact {
private:
    string fullName;
    string phoneNumber;
    string emailAddress;
    string address;
    string birthday;
    string notes;

public:
    Contact() {}

    Contact(const string& name, const string& phone, const string& email,
            const string& addr, const string& bday, const string& note)
        : fullName(name), phoneNumber(phone), emailAddress(email),
          address(addr), birthday(bday), notes(note) {}

    // Task 01
    string getFullName() const {
        return fullName;
    }

    string getPhoneNumber() const {
        return phoneNumber;
    }

    string getEmailAddress() const {
        return emailAddress;
    }

    string getAddress() const {
        return address;
    }

    string getBirthday() const {
        return birthday;
    }

    string getNotes() const {
        return notes;
    }

    void setFullName(const string& name) {
        fullName = name;
    }

    void setPhoneNumber(const string& phone) {
        phoneNumber = phone;
    }

    void setEmailAddress(const string& email) {
        emailAddress = email;
    }

    void setAddress(const string& addr) {
        address = addr;
    }

    void setBirthday(const string& bday) {
        birthday = bday;
    }

    void setNotes(const string& note) {
        notes = note;
    }

    void displayContact() const {
        cout << "Name: " << fullName << endl;
        cout << "Phone: " << phoneNumber << endl;
        cout << "Email: " << emailAddress << endl;
        cout << "Address: " << address << endl;
        cout << "Birthday: " << birthday << endl;
        cout << "Notes: " << notes << endl;
        cout << "-----------------------------" << endl;
    }
};

class Phonebook {
private:
    vector<Contact> contacts;

public:
    void addContact(const Contact& contact) {
        contacts.push_back(contact);
        cout << "Contact added successfully." << endl;
    }

    // Task 02
    void viewContacts() const {
        if (contacts.empty()) {
            cout << "Phonebook is empty." << endl;
            return;
        }

        cout << "\n----- All Contacts -----" << endl;
        for (const Contact& contact : contacts) {
            contact.displayContact();
        }
    }

    // Search contact
    void searchContact(const string& keyword) const {
        bool found = false;
        string searchTerm = toLowerCase(keyword);

        for (const Contact& contact : contacts) {
            string name = toLowerCase(contact.getFullName());
            string phone = toLowerCase(contact.getPhoneNumber());
            string email = toLowerCase(contact.getEmailAddress());

            if (name.find(searchTerm) != string::npos ||
                phone.find(searchTerm) != string::npos ||
                email.find(searchTerm) != string::npos) {
                contact.displayContact();
                found = true;
            }
        }

        if (!found) {
            cout << "No matching contact found." << endl;
        }
    }

    // Edit contact
    void editContact(const string& name) {
        for (Contact& contact : contacts) {
            if (toLowerCase(contact.getFullName()) == toLowerCase(name)) {
                cout << "\nContact found. Leave blank to keep existing information." << endl;

                string newName = getInput("New full name: ");
                string newPhone = getInput("New phone number: ");
                string newEmail = getInput("New email address: ");
                string newAddress = getInput("New address: ");
                string newBirthday = getInput("New birthday: ");
                string newNotes = getInput("New notes: ");

                if (!newName.empty()) {
                    contact.setFullName(newName);
                }

                if (!newPhone.empty()) {
                    if (isValidPhone(newPhone)) {
                        contact.setPhoneNumber(newPhone);
                    } else {
                        cout << "Invalid phone number. Phone number was not updated." << endl;
                    }
                }

                if (!newEmail.empty()) {
                    if (isValidEmail(newEmail)) {
                        contact.setEmailAddress(newEmail);
                    } else {
                        cout << "Invalid email address. Email was not updated." << endl;
                    }
                }

                if (!newAddress.empty()) {
                    contact.setAddress(newAddress);
                }

                if (!newBirthday.empty()) {
                    contact.setBirthday(newBirthday);
                }

                if (!newNotes.empty()) {
                    contact.setNotes(newNotes);
                }

                cout << "Contact updated successfully." << endl;
                return;
            }
        }

        cout << "Contact not found." << endl;
    }

    // Task 03
    void deleteContact(const string& name) {
        for (auto it = contacts.begin(); it != contacts.end(); ++it) {
            if (toLowerCase(it->getFullName()) == toLowerCase(name)) {
                contacts.erase(it);
                cout << "Contact deleted successfully." << endl;
                return;
            }
        }

        cout << "Contact not found." << endl;
    }

    void saveContactsToFile(const string& filename) const {
        ofstream file(filename);

        if (!file.is_open()) {
            cerr << "Error: Unable to open file for writing." << endl;
            return;
        }

        for (const Contact& contact : contacts) {
            file << contact.getFullName() << "|"
                 << contact.getPhoneNumber() << "|"
                 << contact.getEmailAddress() << "|"
                 << contact.getAddress() << "|"
                 << contact.getBirthday() << "|"
                 << contact.getNotes() << endl;
        }

        file.close();
        cout << "Contacts saved successfully to " << filename << endl;
    }

    // Load contacts from file
    void loadContactsFromFile(const string& filename) {
        ifstream file(filename);

        if (!file.is_open()) {
            cerr << "Error: Unable to open file for reading." << endl;
            return;
        }

        contacts.clear();

        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string name, phone, email, address, birthday, notes;

            getline(ss, name, '|');
            getline(ss, phone, '|');
            getline(ss, email, '|');
            getline(ss, address, '|');
            getline(ss, birthday, '|');
            getline(ss, notes, '|');

            if (!name.empty()) {
                contacts.push_back(Contact(name, phone, email, address, birthday, notes));
            }
        }

        file.close();
        cout << "Contacts loaded successfully from " << filename << endl;
    }
};

// Task 4
Contact createContact() {
    string name, phone, email, address, birthday, notes;

    do {
        name = getInput("Enter full name: ");
        if (name.empty()) {
            cout << "Name cannot be empty." << endl;
        }
    } while (name.empty());

    do {
        phone = getInput("Enter phone number: ");
        if (!isValidPhone(phone)) {
            cout << "Invalid phone number. Use digits, spaces, + or - only." << endl;
        }
    } while (!isValidPhone(phone));

    do {
        email = getInput("Enter email address: ");
        if (!isValidEmail(email)) {
            cout << "Invalid email address. Please include '@' and '.'" << endl;
        }
    } while (!isValidEmail(email));

    address = getInput("Enter address: ");
    birthday = getInput("Enter birthday: ");
    notes = getInput("Enter notes: ");

    return Contact(name, phone, email, address, birthday, notes);
}

int main() {
    Phonebook phonebook;
    string input;
    int choice;

    while (true) {
        cout << "\n========== Phonebook Menu ==========" << endl;
        cout << "1. Add Contact" << endl;
        cout << "2. View Contacts" << endl;
        cout << "3. Edit Contact" << endl;
        cout << "4. Delete Contact" << endl;
        cout << "5. Save Contacts to File" << endl;
        cout << "6. Search Contact" << endl;
        cout << "7. Load Contacts from File" << endl;
        cout << "8. Quit" << endl;
        cout << "Enter your choice: ";

        getline(cin, input);

        try {
            choice = stoi(input);
        } catch (...) {
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        switch (choice) {
            case 1: {
                Contact newContact = createContact();
                phonebook.addContact(newContact);
                break;
            }

            case 2: {
                phonebook.viewContacts();
                break;
            }

            case 3: {
                string nameToEdit = getInput("Enter the full name of the contact to edit: ");
                phonebook.editContact(nameToEdit);
                break;
            }

            case 4: {
                string nameToDelete = getInput("Enter the full name of the contact to delete: ");
                phonebook.deleteContact(nameToDelete);
                break;
            }

            case 5: {
                string filename = getInput("Enter filename to save contacts: ");
                phonebook.saveContactsToFile(filename);
                break;
            }

            case 6: {
                string keyword = getInput("Enter name, phone, or email to search: ");
                phonebook.searchContact(keyword);
                break;
            }

            case 7: {
                string filename = getInput("Enter filename to load contacts: ");
                phonebook.loadContactsFromFile(filename);
                break;
            }

            case 8: {
                cout << "Exiting Phonebook. Goodbye!" << endl;
                return 0;
            }

            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }

    return 0;
}