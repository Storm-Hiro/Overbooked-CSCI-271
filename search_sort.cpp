// Name: Shakur OuroGouni
// Project: Book Catalog (Team Overbooked)
// Program: search_sort.cpp (searching and sorting books)

#include <iostream>                                      
#include <string>                                          
#include <cctype>                                         
#include <limits>                                          
#include "book.h"                                          
using namespace std;


static string toLowerCase(string text) {
    for (size_t i = 0; i < text.size(); i++) {             
        text[i] = tolower(static_cast<unsigned char>(text[i]));  
    }
    return text;                                           
}


void searchBooks(const vector<Book>& books) {
    if (books.empty()) {                                   
        cout << "No books in catalog." << endl;
        return;                                            
    }

    string searchTitle;                                    
    cout << "Enter book title to search: ";                
    getline(cin, searchTitle);                             

    string searchLower = toLowerCase(searchTitle);        

    bool found = false;                                    
    for (size_t i = 0; i < books.size(); i++) {            
        if (toLowerCase(books[i].title) == searchLower) {  
            cout << "\nTitle:  " << books[i].title << endl;
            cout << "Author: " << books[i].author << endl;
            cout << "Genre:  " << books[i].genre << endl;
            found = true;                                  
        }
    }

    if (!found) {                                          
        cout << "Book not found." << endl;
    }
}


static string getSortKey(const Book& b, int field) {
    if (field == 1) {                                      
        return toLowerCase(b.title);
    } else if (field == 2) {                               
        return toLowerCase(b.author);
    } else {                                               
        return toLowerCase(b.genre);
    }
}


void sortBooks(vector<Book>& books) {
    if (books.size() < 2) {                                
        cout << "Need at least 2 books to sort." << endl;
        return;
        
    }

    int field;                                             
    do {                                                   
        cout << "\nSort by:\n";
        cout << "1. Title\n";
        cout << "2. Author\n";
        cout << "3. Genre\n";
        cout << "Choose (1-3): ";
        cin >> field;                                      

        if (cin.eof()) {                                   
            return;
        }

        if (cin.fail()) {                                 
            cin.clear();                                  
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  
            field = 0;                                    
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  
        }

        if (field < 1 || field > 3) {                     
            cout << "Invalid choice, try again." << endl;
        }
    } while (field < 1 || field > 3);

    
    for (size_t pass = 0; pass + 1 < books.size(); pass++) {
        for (size_t i = 0; i + 1 < books.size() - pass; i++) {
            if (getSortKey(books[i], field) > getSortKey(books[i + 1], field)) {  
                Book temp = books[i];                      
                books[i] = books[i + 1];                   
                books[i + 1] = temp;                      
            }
        }
    }

    
    if (field == 1) cout << "Books sorted by title." << endl;
    else if (field == 2) cout << "Books sorted by author." << endl;
    else cout << "Books sorted by genre." << endl;

    displayBooks(books);                                   
}