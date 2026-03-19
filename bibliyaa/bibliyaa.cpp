#include <iostream>
#include <limits>
#include <memory>
#include "Library.h"

using namespace std;

void clearScreen() {
    system("cls");
}

void pause() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

int getIntInput(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        try {
            if (!(cin >> value)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                throw invalid_argument("Invalid input. Please enter a number.");
            }
            cin.ignore();
            return value;
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }
    }
}

string getStringInput(const string& prompt) {
    string value;
    cout << prompt;
    try {
        getline(cin, value);
        if (value.empty()) {
            throw invalid_argument("Input cannot be empty");
        }
        return value;
    }
    catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
        return "";
    }
}

int main() {
    Library myLibrary;
    int choice;

    do {
        clearScreen();
        cout << "=== LIBRARY MANAGEMENT SYSTEM ===" << endl;
        cout << "1. Add book" << endl;
        cout << "2. Remove book by ISBN" << endl;
        cout << "3. Find book by title" << endl;
        cout << "4. Display all books" << endl;
        cout << "5. Show book count" << endl;
        cout << "6. Clear library" << endl;
        cout << "7. Test exception handling" << endl;
        cout << "0. Exit" << endl;
        cout << "Choose action: ";

        try {
            cin >> choice;
            cin.ignore();

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                throw invalid_argument("Please enter a valid number");
            }

            switch (choice) {
            case 1: {
                cout << "\n--- Add New Book ---" << endl;

                string title = getStringInput("Enter title: ");
                if (title.empty()) break;

                string author = getStringInput("Enter author: ");
                if (author.empty()) break;

                int year = getIntInput("Enter year: ");

                string isbn = getStringInput("Enter ISBN: ");
                if (isbn.empty()) break;

                try {
                    Book newBook(title, author, year, isbn);
                    myLibrary.addBook(newBook);
                }
                catch (const invalid_argument& e) {
                    cout << "Invalid input: " << e.what() << endl;
                }
                catch (const out_of_range& e) {
                    cout << "Range error: " << e.what() << endl;
                }
                catch (const runtime_error& e) {
                    cout << "Runtime error: " << e.what() << endl;
                }
                catch (const exception& e) {
                    cout << "Error: " << e.what() << endl;
                }
                pause();
                break;
            }

            case 2: {
                cout << "\n--- Remove Book ---" << endl;
                string isbn = getStringInput("Enter ISBN of book to remove: ");
                if (!isbn.empty()) {
                    myLibrary.removeBook(isbn);
                }
                pause();
                break;
            }

            case 3: {
                cout << "\n--- Find Book ---" << endl;
                string title = getStringInput("Enter book title: ");
                if (!title.empty()) {
                    Book* foundBook = myLibrary.findBookByTitle(title);
                    if (foundBook != nullptr) {
                        cout << "\nBook found!" << endl;
                        foundBook->displayInfo();
                    }
                }
                pause();
                break;
            }

            case 4: {
                myLibrary.displayAllBooks();
                pause();
                break;
            }

            case 5: {
                cout << "\nNumber of books in library: " << myLibrary.getBookCount() << endl;
                pause();
                break;
            }

            case 6: {
                myLibrary.clearLibrary();
                pause();
                break;
            }

            case 7: {
                cout << "\n--- Testing Exception Handling ---" << endl;
                cout << "1. Test empty title" << endl;
                cout << "2. Test invalid year" << endl;
                cout << "3. Test duplicate ISBN" << endl;
                cout << "4. Test out of range access" << endl;
                cout << "Choose test: ";

                int testChoice;
                cin >> testChoice;
                cin.ignore();

                try {
                    switch (testChoice) {
                    case 1: {
                        cout << "Creating book with empty title..." << endl;
                        Book("", "Test Author", 2020, "12345");
                        break;
                    }
                    case 2: {
                        cout << "Creating book with invalid year..." << endl;
                        Book("Test Title", "Test Author", -5, "12345");
                        break;
                    }
                    case 3: {
                        cout << "Adding duplicate ISBN..." << endl;
                        Book book1("Book1", "Author1", 2020, "111");
                        Book book2("Book2", "Author2", 2021, "111");
                        myLibrary.addBook(book1);
                        myLibrary.addBook(book2);
                        break;
                    }
                    case 4: {
                        cout << "Accessing out of range index..." << endl;
                        myLibrary.getBookAtIndex(100);
                        break;
                    }
                    default:
                        cout << "Invalid test choice" << endl;
                    }
                }
                catch (const exception& e) {
                    cout << "Exception caught: " << e.what() << endl;
                }
                pause();
                break;
            }

            case 0:
                cout << "\nGoodbye!" << endl;
                break;

            default:
                throw out_of_range("Invalid menu choice. Please select 0-7.");
            }
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
            pause();
        }

    } while (choice != 0);

    return 0;
}