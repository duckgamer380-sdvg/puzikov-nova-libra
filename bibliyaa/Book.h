#pragma once
#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

class Book {
private:
    string title;
    string author;
    int year;
    string isbn;

public:
    Book() : title(""), author(""), year(0), isbn("") {}

    Book(string t, string a, int y, string i) {
        if (t.empty()) throw invalid_argument("Title cannot be empty");
        if (a.empty()) throw invalid_argument("Author cannot be empty");
        if (y <= 0 || y > 2026) throw out_of_range("Year must be between 1 and 2026");
        if (i.empty()) throw invalid_argument("ISBN cannot be empty");

        title = t;
        author = a;
        year = y;
        isbn = i;
    }

    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    int getYear() const { return year; }
    string getIsbn() const { return isbn; }

    void setTitle(string t) {
        if (t.empty()) throw invalid_argument("Title cannot be empty");
        title = t;
    }

    void setAuthor(string a) {
        if (a.empty()) throw invalid_argument("Author cannot be empty");
        author = a;
    }

    void setYear(int y) {
        if (y <= 0 || y > 2026) throw out_of_range("Year must be between 1 and 2026");
        year = y;
    }

    void setIsbn(string i) {
        if (i.empty()) throw invalid_argument("ISBN cannot be empty");
        isbn = i;
    }

    void displayInfo() const {
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        cout << "Year: " << year << endl;
        cout << "ISBN: " << isbn << endl;
        cout << "------------------------" << endl;
    }
};