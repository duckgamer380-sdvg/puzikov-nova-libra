#pragma once
#include "Book.h"
#include <vector>
#include <algorithm>
#include <stdexcept>

class Library {
private:
    vector<Book> books;

public:
    Library() {}

    void addBook(const Book& book) {
        try {
            for (const auto& b : books) {
                if (b.getIsbn() == book.getIsbn()) {
                    throw runtime_error("Book with this ISBN already exists");
                }
            }
            books.push_back(book);
            cout << "Book \"" << book.getTitle() << "\" added to library!" << endl;
        }
        catch (const exception& e) {
            cout << "Error adding book: " << e.what() << endl;
            throw;
        }
    }

    bool removeBook(const string& isbn) {
        try {
            if (isbn.empty()) {
                throw invalid_argument("ISBN cannot be empty");
            }

            auto it = find_if(books.begin(), books.end(),
                [&isbn](const Book& b) { return b.getIsbn() == isbn; });

            if (it != books.end()) {
                cout << "Book \"" << it->getTitle() << "\" removed from library!" << endl;
                books.erase(it);
                return true;
            }
            else {
                throw runtime_error("Book with ISBN " + isbn + " not found");
            }
        }
        catch (const exception& e) {
            cout << "Error removing book: " << e.what() << endl;
            return false;
        }
    }

    Book* findBookByTitle(const string& title) {
        try {
            if (title.empty()) {
                throw invalid_argument("Title cannot be empty");
            }

            auto it = find_if(books.begin(), books.end(),
                [&title](const Book& b) { return b.getTitle() == title; });

            if (it != books.end()) {
                return &(*it);
            }
            else {
                throw runtime_error("Book \"" + title + "\" not found");
            }
        }
        catch (const exception& e) {
            cout << "Error finding book: " << e.what() << endl;
            return nullptr;
        }
    }

    void displayAllBooks() const {
        try {
            if (books.empty()) {
                throw runtime_error("Library is empty!");
            }

            cout << "\n=== ALL BOOKS IN LIBRARY ===" << endl;
            cout << "Total books: " << books.size() << endl;
            cout << "------------------------" << endl;

            for (const auto& book : books) {
                book.displayInfo();
            }
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    int getBookCount() const {
        return books.size();
    }

    void clearLibrary() {
        books.clear();
        cout << "Library cleared!" << endl;
    }

    Book& getBookAtIndex(int index) {
        if (index < 0 || index >= books.size()) {
            throw out_of_range("Index out of range");
        }
        return books[index];
    }
};