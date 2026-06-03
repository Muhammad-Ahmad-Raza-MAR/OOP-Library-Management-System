#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>

using namespace std;
// Base class representing a User
class User {
protected:
    int id;
    string name;

public:
    User(int id, const string& name) : id(id), name(name) {}
    virtual ~User() {}

    int getId() const 
    { 
        return id;
    }
    string getName() const
    {
        return name; 
    }

    virtual void display() const = 0; // Pure virtual function
};

// Derived class representing a Member
class Member : public User {
public:
    Member(int id, const string& name) : User(id, name) {}

    void display() const override {
        cout << "Member ID: " << id << ", Name: " << name << endl;
    }
};
// Base class representing a Book
class Book {
protected:
    int id;
    string title;
    string author;
    bool isAvailable;
    double price;

public:
    Book(int id, const string& title, const string& author, double price)
        : id(id), title(title), author(author), isAvailable(true), price(price) {}

    virtual ~Book() {}

    int getId() const 
    { 
        return id;
    }
    string getTitle() const 
    { 
        return title; 
    }
    string getAuthor() const
    {
        return author;
    }
    bool getAvailability() const
    {
        return isAvailable;
    }
    void setAvailability(bool availability)
    { 
        isAvailable = availability;
    }
    double getPrice() const
    {
        return price; 
    }

    virtual void display() const = 0; // Pure virtual function
};

// Derived class representing an EBook
class EBook : public Book {
public:
    EBook(int id, const string& title, const string& author, double price)
        : Book(id, title, author, price) {}

    void display() const override {
        cout << "E-Book ID: " << id << ", Title: " << title
            << ", Author: " << author << ", Price: $" << price
            << ", Available: " << (isAvailable ? "Yes" : "No") << endl;
    }
};

// Derived class representing a PrintedBook
class PrintedBook : public Book {
public:
    PrintedBook(int id, const string& title, const string& author, double price)
        : Book(id, title, author, price) {}

    void display() const override {
        cout << "Printed Book ID: " << id << ", Title: " << title
            << ", Author: " << author << ", Price: $" << price
            << ", Available: " << (isAvailable ? "Yes" : "No") << endl;
    }
};
// Class representing the Library
class Library {
private:
    vector<Book*> books; // Polymorphic vector of books
    vector<User*> users; // Polymorphic vector of users
    map<int, int> issuedBooks; // Map of Book ID to User ID

public:
    ~Library() {
        for (auto book : books)
        {
            delete book;
        }
        for (auto user : users)
        {
            delete user;
        }
    }

    void addBook(Book* book)
    {
        books.push_back(book);
    }

    void addUser(User* user) 
    {
        users.push_back(user);
    }

    void issueBook(int bookId, int userId)
    {
        auto bookIt = find_if(books.begin(), books.end(), [bookId](Book* book)  { return book->getId() == bookId;  });

        if (bookIt != books.end()) {
            if ((*bookIt)->getAvailability()) {
                (*bookIt)->setAvailability(false);
                issuedBooks[bookId] = userId;
                cout << "Book issued successfully.\n";
            }
            else {
                cout << "Book is already issued.\n";
            }
        }
        else {
            cout << "Book not found.\n";
        }
    }

    void returnBook(int bookId) {
        auto bookIt = find_if(books.begin(), books.end(), [bookId](Book* book) {
            return book->getId() == bookId;
            });

        if (bookIt != books.end()) {
            if (!(*bookIt)->getAvailability()) {
                (*bookIt)->setAvailability(true);
                issuedBooks.erase(bookId);
                cout << "Book returned successfully.\n";
            }
            else {
                cout << "Book was not issued.\n";
            }
        }
        else {
            cout << "Book not found.\n";
        }
    }

    void displayBooks() const {
        cout << "\nBooks in the library:\n";
        for (const auto& book : books) {
            book->display();
        }
    }

    void displayUsers() const {
        cout << "\nUsers of the library:\n";
        for (const auto& user : users) {
            user->display();
        }
    }

    void displayIssuedBooks() const {
        cout << "\nIssued books:\n";
        if (issuedBooks.empty()) {
            cout << "No books are currently issued.\n";
            return;
        }
        for (const auto& pair : issuedBooks) {
            int bookId = pair.first;
            int userId = pair.second;

            auto bookIt = find_if(books.begin(), books.end(), [bookId](Book* book) {
                return book->getId() == bookId;
                });

            auto userIt = find_if(users.begin(), users.end(), [userId](User* user) {
                return user->getId() == userId;
                });

            if (bookIt != books.end() && userIt != users.end()) {
                cout << "Book ID: " << bookId << " (" << (*bookIt)->getTitle() << ") "
                    << "is issued to User ID: " << userId << " (" << (*userIt)->getName() << ")\n";
            }
        }
    }

    void searchBookByTitle(const string& title) const {
        cout << "\nSearching for books with title containing \"" << title << "\":\n";
        for (const auto& book : books) {
            if (book->getTitle().find(title) != string::npos) {
                book->display();
            }
        }
    }

    void searchBookByAuthor(const string& author) const {
        cout << "\nSearching for books by author \"" << author << "\":\n";
        for (const auto& book : books) {
            if (book->getAuthor() == author) {
                book->display();
            }
        }
    }

    void removeBook(int bookId) {
        auto bookIt = find_if(books.begin(), books.end(), [bookId](Book* book) {
            return book->getId() == bookId;
            });

        if (bookIt != books.end()) {
            delete* bookIt; // Delete the book object
            books.erase(bookIt);
            cout << "Book removed successfully.\n";
        }
        else {
            cout << "Book not found.\n";
        }
    }

    void removeUser(int userId) {
        auto userIt = find_if(users.begin(), users.end(), [userId](User* user) {
            return user->getId() == userId;
            });

        if (userIt != users.end()) {
            delete* userIt; // Delete the user object
            users.erase(userIt);
            cout << "User removed successfully.\n";
        }
        else {
            cout << "User not found.\n";
        }
    }
};
int main() {
    Library library;

    int choice;
    do {
        cout << "\nLibrary Management System Menu:\n";
        cout << "1. Add Book\n";
        cout << "2. Add User\n";
        cout << "3. Issue Book\n";
        cout << "4. Return Book\n";
        cout << "5. Display Books\n";
        cout << "6. Display Users\n";
        cout << "7. Display Issued Books\n";
        cout << "8. Search Book by Title\n";
        cout << "9. Search Book by Author\n";
        cout << "10. Remove Book\n";
        cout << "11. Remove User\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            int id, type;
            string title, author;
            double price;
            cout << "Enter Book ID: ";
            cin >> id;
            cout << "Enter Book Title: ";
            cin.ignore(); // Ignore newline character from previous input
            getline(cin, title);
            cout << "Enter Book Author: ";
            getline(cin, author);
            cout << "Enter Book Price: ";
            cin >> price;
            cout << "Enter Book Type (1 for E-Book, 2 for Printed Book): ";
            cin >> type;
            if (type == 1) {
                library.addBook(new EBook(id, title, author, price));
            }
            else if (type == 2) {
                library.addBook(new PrintedBook(id, title, author, price));
            }
            else {
                cout << "Invalid book type.\n";
            }
            break;
        }
        case 2: {
            int id;
            string name;
            cout << "Enter User ID: ";
            cin >> id;
            cout << "Enter User Name: ";
            cin.ignore(); // Ignore newline character from previous input
            getline(cin, name);
            library.addUser(new Member(id, name));
            break;
        }
        case 3: {
            int bookId, userId;
            cout << "Enter Book ID to issue: ";
            cin >> bookId;
            cout << "Enter User ID to issue to: ";
            cin >> userId;
            library.issueBook(bookId, userId);
            break;
        }
        case 4: {
            int bookId;
            cout << "Enter Book ID to return: ";
            cin >> bookId;
            library.returnBook(bookId);
            break;
        }
        case 5:
            library.displayBooks();
            break;
        case 6:
            library.displayUsers();
            break;
        case 7:
            library.displayIssuedBooks();
            break;
        case 8: {
            string title;
            cout << "Enter Title to search: ";
            cin.ignore(); // Ignore newline character from previous input
            getline(cin, title);
            library.searchBookByTitle(title);
            break;
        }
        case 9: {
            string author;
            cout << "Enter Author to search: ";
            cin.ignore(); // Ignore newline character from previous input
            getline(cin, author);
            library.searchBookByAuthor(author);
            break;
        }
        case 10: {
            int bookId;
            cout << "Enter Book ID to remove: ";
            cin >> bookId;
            library.removeBook(bookId);
            break;
        }
        case 11: {
            int userId;
            cout << "Enter User ID to remove: ";
            cin >> userId;
            library.removeUser(userId);
            break;
        }
        case 0:
            cout << "Exiting the system.\n";
            break;
        default:
            cout << "Invalid choice. Please try again.\n";
            break;
        }
    } while (choice != 0);

    return 0;
}
