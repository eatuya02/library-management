
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>

using namespace std;

// Book class to represent books in the library
class Book {
private:
    string isbn;
    string title;
    string author;
    int publicationYear;
    int totalCopies;
    int availableCopies;

public:
    // Constructor
    Book(string isbn, string title, string author, int year, int copies)
        : isbn(isbn), title(title), author(author), publicationYear(year), 
          totalCopies(copies), availableCopies(copies) {}

    // Getters
    string getIsbn() const { return isbn; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    int getPublicationYear() const { return publicationYear; }
    int getTotalCopies() const { return totalCopies; }
    int getAvailableCopies() const { return availableCopies; }

    // Setters
    void setTitle(const string& newTitle) { title = newTitle; }
    void setAuthor(const string& newAuthor) { author = newAuthor; }
    void setPublicationYear(int year) { publicationYear = year; }
    void setTotalCopies(int copies) { 
        totalCopies = copies; 
        if (availableCopies > totalCopies) {
            availableCopies = totalCopies;
        }
    }

    // Borrow a book
    bool borrowBook() {
        if (availableCopies > 0) {
            availableCopies--;
            return true;
        }
        return false;
    }

    // Return a book
    void returnBook() {
        if (availableCopies < totalCopies) {
            availableCopies++;
        }
    }

    // Display book information
    void displayInfo() const {
        cout << "ISBN: " << isbn << endl;
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        cout << "Publication Year: " << publicationYear << endl;
        cout << "Copies: " << availableCopies << "/" << totalCopies << endl;
    }
};

// User class to represent library users
class User {
private:
    string userId;
    string name;
    vector<string> borrowedBooks;

public:
    // Constructor
    User(string id, string name) : userId(id), name(name) {}

    // Getters
    string getUserId() const { return userId; }
    string getName() const { return name; }
    vector<string> getBorrowedBooks() const { return borrowedBooks; }

    // Setters
    void setName(const string& newName) { name = newName; }

    // Borrow a book
    bool borrowBook(const string& isbn) {
        if (find(borrowedBooks.begin(), borrowedBooks.end(), isbn) != borrowedBooks.end()) {
            return false; // Already borrowed
        }
        borrowedBooks.push_back(isbn);
        return true;
    }

    // Return a book
    bool returnBook(const string& isbn) {
        auto it = find(borrowedBooks.begin(), borrowedBooks.end(), isbn);
        if (it != borrowedBooks.end()) {
            borrowedBooks.erase(it);
            return true;
        }
        return false;
    }

    // Display user information
    void displayInfo() const {
        cout << "User ID: " << userId << endl;
        cout << "Name: " << name << endl;
        cout << "Borrowed Books: " << borrowedBooks.size() << endl;
        for (const string& isbn : borrowedBooks) {
            cout << "  - " << isbn << endl;
        }
    }
};

// Library class to manage the library system
class Library {
private:
    vector<Book> books;
    vector<User> users;

public:
    // Add a new book to the library
    bool addBook(const string& isbn, const string& title, const string& author, 
                 int year, int copies) {
        for (Book& book : books) {
            if (book.getIsbn() == isbn) {
                book.setTotalCopies(book.getTotalCopies() + copies);
                return true;
            }
        }
        books.push_back(Book(isbn, title, author, year, copies));
        return true;
    }

    // Remove a book from the library
    bool removeBook(const string& isbn) {
        for (auto it = books.begin(); it != books.end(); ++it) {
            if (it->getIsbn() == isbn) {
                books.erase(it);
                return true;
            }
        }
        return false;
    }

    // Search for books by title
    vector<Book> searchByTitle(const string& title) const {
        vector<Book> result;
        for (const Book& book : books) {
            if (book.getTitle().find(title) != string::npos) {
                result.push_back(book);
            }
        }
        return result;
    }

    // Search for books by author
    vector<Book> searchByAuthor(const string& author) const {
        vector<Book> result;
        for (const Book& book : books) {
            if (book.getAuthor().find(author) != string::npos) {
                result.push_back(book);
            }
        }
        return result;
    }

    // Search for a book by ISBN
    Book* searchByIsbn(const string& isbn) {
        for (Book& book : books) {
            if (book.getIsbn() == isbn) {
                return &book;
            }
        }
        return nullptr;
    }

    // Register a new user
    bool registerUser(const string& userId, const string& name) {
        for (const User& user : users) {
            if (user.getUserId() == userId) {
                return false;
            }
        }
        users.push_back(User(userId, name));
        return true;
    }

    // Remove a user
    bool removeUser(const string& userId) {
        for (auto it = users.begin(); it != users.end(); ++it) {
            if (it->getUserId() == userId) {
                users.erase(it);
                return true;
            }
        }
        return false;
    }

    // Find a user by ID
    User* findUser(const string& userId) {
        for (User& user : users) {
            if (user.getUserId() == userId) {
                return &user;
            }
        }
        return nullptr;
    }

    // Borrow a book
    bool borrowBook(const string& userId, const string& isbn) {
        User* user = findUser(userId);
        if (!user) return false;

        Book* book = searchByIsbn(isbn);
        if (!book) return false;

        if (book->getAvailableCopies() <= 0) return false;

        if (!user->borrowBook(isbn)) return false;

        book->borrowBook();
        return true;
    }

    // Return a book
    bool returnBook(const string& userId, const string& isbn) {
        User* user = findUser(userId);
        if (!user) return false;

        Book* book = searchByIsbn(isbn);
        if (!book) return false;

        if (!user->returnBook(isbn)) return false;

        book->returnBook();
        return true;
    }

    // Display all books
    void displayAllBooks() const {
        cout << "===== Library Books =====" << endl;
        if (books.empty()) {
            cout << "No books in the library." << endl;
            return;
        }
        for (const Book& book : books) {
            cout << "------------------------" << endl;
            book.displayInfo();
        }
        cout << "=========================" << endl;
    }

    // Display all users
    void displayAllUsers() const {
        cout << "===== Library Users =====" << endl;
        if (users.empty()) {
            cout << "No users in the library." << endl;
            return;
        }
        for (const User& user : users) {
            cout << "------------------------" << endl;
            user.displayInfo();
        }
        cout << "=========================" << endl;
    }
};

// --- Function Declarations ---
void displayMenu();
void displayBookMenu();
void displayUserMenu();
void displayBorrowReturnMenu();
void displaySearchMenu();
void clearInputBuffer();
void runTestCases(Library& library);

// --- Function Implementations ---
void displayMenu() {
    cout << "\n===== Library Management System =====" << endl;
    cout << "1. Book Management" << endl;
    cout << "2. User Management" << endl;
    cout << "3. Borrow/Return Books" << endl;
    cout << "4. Search Books" << endl;
    cout << "5. Display All Books" << endl;
    cout << "6. Display All Users" << endl;
    cout << "7. Run Test Cases" << endl;
    cout << "0. Exit" << endl;
    cout << "=====================================" << endl;
    cout << "Enter your choice: ";
}

void displayBookMenu() {
    cout << "\n===== Book Management =====" << endl;
    cout << "1. Add a Book" << endl;
    cout << "2. Remove a Book" << endl;
    cout << "0. Back to Main Menu" << endl;
    cout << "===========================" << endl;
    cout << "Enter your choice: ";
}

void displayUserMenu() {
    cout << "\n===== User Management =====" << endl;
    cout << "1. Register a User" << endl;
    cout << "2. Remove a User" << endl;
    cout << "0. Back to Main Menu" << endl;
    cout << "===========================" << endl;
    cout << "Enter your choice: ";
}

void displayBorrowReturnMenu() {
    cout << "\n===== Borrow/Return Books =====" << endl;
    cout << "1. Borrow a Book" << endl;
    cout << "2. Return a Book" << endl;
    cout << "0. Back to Main Menu" << endl;
    cout << "===============================" << endl;
    cout << "Enter your choice: ";
}

void displaySearchMenu() {
    cout << "\n===== Search Books =====" << endl;
    cout << "1. Search by Title" << endl;
    cout << "2. Search by Author" << endl;
    cout << "3. Search by ISBN" << endl;
    cout << "0. Back to Main Menu" << endl;
    cout << "=========================" << endl;
    cout << "Enter your choice: ";
}

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void runTestCases(Library& library) {
    cout << "\n===== Running Test Cases =====" << endl;
    // Test 1: Add books
    cout << "\nTest 1: Adding books..." << endl;
    library.addBook("978-3-16-148410-0", "The Great Gatsby", "F. Scott Fitzgerald", 1925, 3);
    library.addBook("978-0-13-110362-7", "The C Programming Language", "Brian Kernighan, Dennis Ritchie", 1978, 5);
    library.addBook("978-0-262-03293-3", "Introduction to Algorithms", "Thomas H. Cormen", 1990, 2);
    cout << "Added 3 books." << endl;
    
    // Test 2: Register users
    cout << "\nTest 2: Registering users..." << endl;
    library.registerUser("U001", "John Doe");
    library.registerUser("U002", "Jane Smith");
    cout << "Registered 2 users." << endl;
    
    // Test 3: Borrow books
    cout << "\nTest 3: Borrowing books..." << endl;
    cout << "John Doe borrowing 'The Great Gatsby': " << (library.borrowBook("U001", "978-3-16-148410-0") ? "SUCCESS" : "FAILED") << endl;
    cout << "John Doe borrowing 'The C Programming Language': " << (library.borrowBook("U001", "978-0-13-110362-7") ? "SUCCESS" : "FAILED") << endl;
    cout << "Non-existent user borrowing book: " << (!library.borrowBook("U003", "978-3-16-148410-0") ? "SUCCESS (Expected)" : "FAILED") << endl;
    
    // Test 4: Return books
    cout << "\nTest 4: Returning books..." << endl;
    cout << "John Doe returning 'The Great Gatsby': " << (library.returnBook("U001", "978-3-16-148410-0") ? "SUCCESS" : "FAILED") << endl;
    cout << "Jane Smith returning 'The Great Gatsby': " << (!library.returnBook("U002", "978-3-16-148410-0") ? "SUCCESS (Expected)" : "FAILED") << endl;
    
    cout << "\n===== Test Cases Completed =====" << endl;
}

// --- Main Function ---
int main() {
    Library library;
    int choice, subChoice;
    string isbn, title, author, userId, name;
    int year, copies;

    do {
        displayMenu();
        cin >> choice;
        clearInputBuffer();

        switch (choice) {
            case 1: // Book Management
                do {
                    displayBookMenu();
                    cin >> subChoice;
                    clearInputBuffer();
                    if (subChoice == 1) {
                        cout << "\nEnter ISBN: "; getline(cin, isbn);
                        cout << "Enter Title: "; getline(cin, title);
                        cout << "Enter Author: "; getline(cin, author);
                        cout << "Enter Publication Year: "; cin >> year;
                        cout << "Enter Number of Copies: "; cin >> copies;
                        clearInputBuffer();
                        if (library.addBook(isbn, title, author, year, copies)) {
                            cout << "\nBook added successfully!" << endl;
                        } else { cout << "\nFailed to add book." << endl; }
                    } else if (subChoice == 2) {
                        cout << "\nEnter ISBN of the book to remove: "; getline(cin, isbn);
                        if (library.removeBook(isbn)) { cout << "\nBook removed successfully!" << endl; }
                        else { cout << "\nFailed to remove book. Book not found." << endl; }
                    } else if (subChoice != 0) { cout << "\nInvalid choice." << endl; }
                } while (subChoice != 0);
                break;

            case 2: // User Management
                do {
                    displayUserMenu();
                    cin >> subChoice;
                    clearInputBuffer();
                    if (subChoice == 1) {
                        cout << "\nEnter User ID: "; getline(cin, userId);
                        cout << "Enter Name: "; getline(cin, name);
                        if (library.registerUser(userId, name)) { cout << "\nUser registered successfully!" << endl; }
                        else { cout << "\nFailed to register user. User ID already exists." << endl; }
                    } else if (subChoice == 2) {
                        cout << "\nEnter User ID of the user to remove: "; getline(cin, userId);
                        if (library.removeUser(userId)) { cout << "\nUser removed successfully!" << endl; }
                        else { cout << "\nFailed to remove user. User not found." << endl; }
                    } else if (subChoice != 0) { cout << "\nInvalid choice." << endl; }
                } while (subChoice != 0);
                break;

            case 3: // Borrow/Return
                do {
                    displayBorrowReturnMenu();
                    cin >> subChoice;
                    clearInputBuffer();
                    if (subChoice == 1) {
                        cout << "\nEnter User ID: "; getline(cin, userId);
                        cout << "Enter ISBN of the book to borrow: "; getline(cin, isbn);
                        if (library.borrowBook(userId, isbn)) { cout << "\nBook borrowed successfully!" << endl; }
                        else { cout << "\nFailed to borrow book." << endl; }
                    } else if (subChoice == 2) {
                        cout << "\nEnter User ID: "; getline(cin, userId);
                        cout << "Enter ISBN of the book to return: "; getline(cin, isbn);
                        if (library.returnBook(userId, isbn)) { cout << "\nBook returned successfully!" << endl; }
                        else { cout << "\nFailed to return book." << endl; }
                    } else if (subChoice != 0) { cout << "\nInvalid choice." << endl; }
                } while (subChoice != 0);
                break;

            case 4: // Search
                 do {
                    displaySearchMenu();
                    cin >> subChoice;
                    clearInputBuffer();
                    if (subChoice == 1) {
                        cout << "\nEnter title to search: "; getline(cin, title);
                        vector<Book> results = library.searchByTitle(title);
                        if (results.empty()) { cout << "\nNo books found." << endl; }
                        else { for (const Book& book : results) { cout << "------------------------" << endl; book.displayInfo(); } }
                    } else if (subChoice == 2) {
                        cout << "\nEnter author to search: "; getline(cin, author);
                        vector<Book> results = library.searchByAuthor(author);
                        if (results.empty()) { cout << "\nNo books found." << endl; }
                        else { for (const Book& book : results) { cout << "------------------------" << endl; book.displayInfo(); } }
                    } else if (subChoice == 3) {
                        cout << "\nEnter ISBN to search: "; getline(cin, isbn);
                        Book* book = library.searchByIsbn(isbn);
                        if (!book) { cout << "\nNo book found." << endl; }
                        else { cout << "------------------------" << endl; book->displayInfo(); }
                    } else if (subChoice != 0) { cout << "\nInvalid choice." << endl; }
                } while (subChoice != 0);
                break;

            case 5: library.displayAllBooks(); break;
            case 6: library.displayAllUsers(); break;
            case 7: runTestCases(library); break;
            case 0: cout << "\nGoodbye!" << endl; break;
            default: cout << "\nInvalid choice. Please try again." << endl;
        }
    } while (choice != 0);

    return 0;
}
