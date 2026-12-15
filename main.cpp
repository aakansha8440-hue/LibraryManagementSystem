#include <iostream>
#include <vector>
#include <string>
#include <limits>
using namespace std;

// Book class
class Book {
public:
    int id;
    string title;
    string author;
    bool issued;
    int issuedTo;

    Book(int i, string t, string a) {
        id = i;
        title = t;
        author = a;
        issued = false;
        issuedTo = -1;
    }
};

// Member class
class Member {
public:
    int id;
    string name;

    Member(int i, string n) {
        id = i;
        name = n;
    }
};

// Library class
class Library {
private:
    vector<Book> books;
    vector<Member> members;

public:

    // Add a new book
    void addBook() {
        string title, author;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter book title: ";
        getline(cin, title);

        cout << "Enter author name: ";
        getline(cin, author);

        int id = books.size() + 1;

        books.push_back(Book(id, title, author));

        cout << "Book added successfully! Book ID: "
             << id << endl;
    }

    // Register a new member
    void addMember() {
        string name;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter member name: ";
        getline(cin, name);

        int id = members.size() + 1;

        members.push_back(Member(id, name));

        cout << "Member registered successfully! Member ID: "
             << id << endl;
    }

    // Display all books
    void displayBooks() {
        if (books.empty()) {
            cout << "No books available.\n";
            return;
        }

        cout << "\n----- BOOK LIST -----\n";

        for (const auto& book : books) {
            cout << "ID: " << book.id
                 << "\nTitle: " << book.title
                 << "\nAuthor: " << book.author
                 << "\nStatus: "
                 << (book.issued ? "Issued" : "Available")
                 << "\n-------------------\n";
        }
    }

    // Search books by title or author
    void searchBook() {
        string keyword;
        bool found = false;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter title or author to search: ";
        getline(cin, keyword);

        for (const auto& book : books) {
            if (book.title.find(keyword) != string::npos ||
                book.author.find(keyword) != string::npos) {

                cout << "\nBook ID: " << book.id
                     << "\nTitle: " << book.title
                     << "\nAuthor: " << book.author
                     << "\nStatus: "
                     << (book.issued ? "Issued" : "Available")
                     << endl;

                found = true;
            }
        }

        if (!found) {
            cout << "Book not found.\n";
        }
    }

    // Issue a book
    void issueBook() {
        int bookId, memberId;

        cout << "Enter Book ID: ";
        cin >> bookId;

        cout << "Enter Member ID: ";
        cin >> memberId;

        bool memberFound = false;

        for (const auto& member : members) {
            if (member.id == memberId) {
                memberFound = true;
                break;
            }
        }

        if (!memberFound) {
            cout << "Member not found.\n";
            return;
        }

        for (auto& book : books) {
            if (book.id == bookId) {

                if (book.issued) {
                    cout << "Book is already issued.\n";
                    return;
                }

                book.issued = true;
                book.issuedTo = memberId;

                cout << "Book issued successfully!\n";
                return;
            }
        }

        cout << "Book not found.\n";
    }

    // Return a book
    void returnBook() {
        int bookId;

        cout << "Enter Book ID to return: ";
        cin >> bookId;

        for (auto& book : books) {
            if (book.id == bookId) {

                if (!book.issued) {
                    cout << "This book is not issued.\n";
                    return;
                }

                book.issued = false;
                book.issuedTo = -1;

                cout << "Book returned successfully!\n";
                return;
            }
        }

        cout << "Book not found.\n";
    }
};

// Main function
int main() {
    Library library;
    int choice;

    do {
        cout << "\n===== LIBRARY MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Book\n";
        cout << "2. Add Member\n";
        cout << "3. Display All Books\n";
        cout << "4. Search Book\n";
        cout << "5. Issue Book\n";
        cout << "6. Return Book\n";
        cout << "7. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                library.addBook();
                break;

            case 2:
                library.addMember();
                break;

            case 3:
                library.displayBooks();
                break;

            case 4:
                library.searchBook();
                break;

            case 5:
                library.issueBook();
                break;

            case 6:
                library.returnBook();
                break;

            case 7:
                cout << "Thank you for using Library Management System!\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 7);

    return 0;
}
