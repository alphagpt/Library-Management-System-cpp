#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    bool isIssued;

    Book(int i, string t, string a, bool issued = false) {
        id = i;
        title = t;
        author = a;
        isIssued = issued;
    }

    void display() {
        cout << "ID: " << id
             << " | Title: " << title
             << " | Author: " << author
             << " | Status: " << (isIssued ? "Issued" : "Available") 
             << endl;
    }
};

class Library {
private:
    vector<Book> books;

    void saveToFile() {
        ofstream file("library.txt");
        for (auto &b : books) {
            file << b.id << "," << b.title << "," << b.author << "," << b.isIssued << "\n";
        }
        file.close();
    }

    void loadFromFile() {
        books.clear();
        ifstream file("library.txt");
        int id; string title, author; bool issued;
        string line;
        while (getline(file, line)) {
            size_t pos1 = line.find(",");
            size_t pos2 = line.find(",", pos1 + 1);
            size_t pos3 = line.find(",", pos2 + 1);

            id = stoi(line.substr(0, pos1));
            title = line.substr(pos1 + 1, pos2 - pos1 - 1);
            author = line.substr(pos2 + 1, pos3 - pos2 - 1);
            issued = stoi(line.substr(pos3 + 1));

            books.push_back(Book(id, title, author, issued));
        }
        file.close();
    }

public:
    Library() { loadFromFile(); }

    void addBook() {
        int id; string title, author;
        cout << "Enter Book ID: "; cin >> id;
        cin.ignore();
        cout << "Enter Title: "; getline(cin, title);
        cout << "Enter Author: "; getline(cin, author);
        books.push_back(Book(id, title, author, false));
        saveToFile();
        cout << "Book added successfully!\n";
    }

    void viewBooks() {
        cout << "\n--- Book List ---\n";
        for (auto &b : books) b.display();
        cout << endl;
    }

    void issueBook() {
        int id;
        cout << "Enter Book ID to issue: "; cin >> id;
        for (auto &b : books) {
            if (b.id == id && !b.isIssued) {
                b.isIssued = true;
                saveToFile();
                cout << "Book issued successfully!\n";
                return;
            }
        }
        cout << "Book not available or already issued.\n";
    }

    void returnBook() {
        int id;
        cout << "Enter Book ID to return: "; cin >> id;
        for (auto &b : books) {
            if (b.id == id && b.isIssued) {
                b.isIssued = false;
                saveToFile();
                cout << "Book returned successfully!\n";
                return;
            }
        }
        cout << "Invalid Book ID or book was not issued.\n";
    }
};

int main() {
    Library lib;
    int choice;

    do {
        cout << "\n====== Library Management System ======\n";
        cout << "1. Add Book\n";
        cout << "2. View All Books\n";
        cout << "3. Issue Book\n";
        cout << "4. Return Book\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: lib.addBook(); break;
            case 2: lib.viewBooks(); break;
            case 3: lib.issueBook(); break;
            case 4: lib.returnBook(); break;
            case 5: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 5);

    return 0;
}
