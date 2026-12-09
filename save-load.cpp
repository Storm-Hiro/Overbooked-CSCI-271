// save-load - Saving and loading the catalog
// This was made in a rush with the help of claude.ai as Assetou Sacko did not communicate back
#include <iostream>   
#include <string>     
#include <fstream>    
#include <cctype>     
#include "book.h"
using namespace std;


const string DATA_FILE = "books.txt";


bool saveBooks(const vector<Book>& books) {
    ofstream outFile(DATA_FILE); 

    if (!outFile.is_open()) {
        return false;  
    }


    for (const Book& b : books) {
        outFile << b.title  << '\n';
        outFile << b.author << '\n';
        outFile << b.genre  << '\n';
    }

    return outFile.good(); 
}


bool loadBooks(vector<Book>& books) {
    ifstream inFile(DATA_FILE);

    if (!inFile.is_open()) {
        return false;  
    }
        books.clear();      

    Book b;

    while (getline(inFile, b.title) &&
           getline(inFile, b.author) &&
           getline(inFile, b.genre)) {
        books.push_back(b);
    }

    return true;
}


static string toLowerCase(string text) {
    for (size_t i = 0; i < text.size(); i++) {             
        text[i] = tolower(static_cast<unsigned char>(text[i]));  
    }
    return text;                                          
}


void deleteBook(vector<Book>& books) {
    if (books.empty()) {                                  
        cout << "No books in catalog." << endl;
        return;
    }

    string deleteTitle;                                   
    cout << "Enter book title to delete: ";                
    getline(cin, deleteTitle);                            

    string deleteLower = toLowerCase(deleteTitle);         

    int index = -1;                                        
    for (size_t i = 0; i < books.size(); i++) {            
        if (toLowerCase(books[i].title) == deleteLower) {  
            index = static_cast<int>(i);                   
            break;  
        }                                       
    }

    if (index == -1) {                                    
        cout << "Book not found." << endl;
        return;
    }

    
    for (size_t i = index; i + 1 < books.size(); i++) {
        books[i] = books[i + 1];                          
    }

    books.pop_back();                                      
    cout << "Book deleted." << endl;
}
