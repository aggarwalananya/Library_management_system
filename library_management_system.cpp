#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;

struct Book {
    int id;
    string title;
    string author;
    bool issued;
};

const string FILE_NAME = "books.txt";

vector<Book> loadBooks() {
    vector<Book> list;
    ifstream file(FILE_NAME);
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string idStr, issuedStr;
        Book b;
        getline(ss, idStr, ',');
        getline(ss, b.title, ',');
        getline(ss, b.author, ',');
        getline(ss, issuedStr, ',');
        b.id = stoi(idStr);
        b.issued = (issuedStr == "1");
        list.push_back(b);
    }
    return list;
}

void saveBooks(vector<Book> &list) {
    ofstream file(FILE_NAME);
    for (auto &b : list) {
        file << b.id << "," << b.title << "," << b.author << "," << (b.issued ? "1" : "0") << "\n";
    }
}

void addBook() {
    vector<Book> list = loadBooks();
    Book b;
    cout << "Enter Book ID: "; cin >> b.id;
    cin.ignore();
    cout << "Enter Title: "; getline(cin, b.title);
    cout << "Enter Author: "; getline(cin, b.author);
    b.issued = false;
    list.push_back(b);
    saveBooks(list);
    cout << "Book added successfully!\n";
}

void displayBooks() {
    vector<Book> list = loadBooks();
    if (list.empty()) {
        cout << "No books found.\n";
        return;
    }
    for (auto &b : list) {
        cout << "ID: " << b.id << " | Title: " << b.title << " | Author: " << b.author
             << " | Status: " << (b.issued ? "Issued" : "Available") << "\n";
    }
}

void issueBook() {
    int id;
    cout << "Enter Book ID to issue: "; cin >> id;
    vector<Book> list = loadBooks();
    for (auto &b : list) {
        if (b.id == id) {
            if (b.issued) {
                cout << "Book already issued.\n";
                return;
            }
            b.issued = true;
            saveBooks(list);
            cout << "Book issued successfully.\n";
            return;
        }
    }
    cout << "Book not found.\n";
}

void returnBook() {
    int id;
    cout << "Enter Book ID to return: "; cin >> id;
    vector<Book> list = loadBooks();
    for (auto &b : list) {
        if (b.id == id) {
            b.issued = false;
            saveBooks(list);
            cout << "Book returned successfully.\n";
            return;
        }
    }
    cout << "Book not found.\n";
}

int main() {
    int choice;
    do {
        cout << "\n===== Library Management System =====\n";
        cout << "1. Add Book\n2. Display Books\n3. Issue Book\n4. Return Book\n5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: issueBook(); break;
            case 4: returnBook(); break;
            case 5: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 5);
    return 0;
}
