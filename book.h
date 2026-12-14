// book.h - Shared declarations for the Book Catalog (Team Overbooked)
// Owner: Blake Bonnick. Do NOT change signatures without telling the team.
#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <vector>

struct Book {
    std::string title;
    std::string author;
    std::string genre;
};

//Nazir Hossain: add-display-books.cpp
void addBook(std::vector<Book>& books);
void displayBooks(const std::vector<Book>& books);

//Shakur OuroGouni: search_sort.cpp 
void searchBooks(const std::vector<Book>& books);
void sortBooks(std::vector<Book>& books);

//Assetou Sacko: save-load.cpp
//File format: 3 lines per book (title, author, genre), see save-load.cpp
extern const std::string DATA_FILE;   // "books.txt"
void deleteBook(std::vector<Book>& books);
bool saveBooks(const std::vector<Book>& books);  // returns true on success
bool loadBooks(std::vector<Book>& books);        // returns true if file was read

#endif