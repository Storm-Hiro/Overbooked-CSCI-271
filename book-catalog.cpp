// Book Catalog (Team Overbooked)
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>
#include <cctype>
using namespace std;

struct Book {
    string title;
    string author;
    string genre;
};

const string DATA_FILE = "books.txt";   // 3 lines per book: title, author, genre


static string toLowerCase(string text) {
    for (size_t i = 0; i < text.size(); i++) {             
        text[i] = tolower(static_cast<unsigned char>(text[i]));  
    }
    return text;                                          
}


// add-display-books.cpp - Adding and displaying books
// Assigned to: Nazir Hossain (see book.h)

// Asks until the user types something that isn't blank.
// Returns false if input is closed.
static bool readField(const string& prompt, string& value) {
    while (true) {
        cout << prompt;
        if (!getline(cin, value)) {
            return false;
        }
        if (value.find_first_not_of(" \t\r") != string::npos) {
            return true;
        }
        cout << "This cannot be empty." << endl;
    }
}

void addBook(vector<Book>& books) {
    Book b;

    if (!readField("Enter book title: ", b.title) ||
        !readField("Enter author: ", b.author) ||
        !readField("Enter genre: ", b.genre)) {
        return;
    }

    books.push_back(b);
    cout << "Book added successfully!" << endl;
}

void displayBooks(const vector<Book>& books) {
    if (books.empty()) {
        cout << "No books in catalog." << endl;
        return;
    }

    cout << "\n===== BOOK CATALOG =====" << endl;

    for (size_t i = 0; i < books.size(); i++) {
        cout << "\nBook #" << i + 1 << endl;
        cout << "Title:  " << books[i].title << endl;
        cout << "Author: " << books[i].author << endl;
        cout << "Genre:  " << books[i].genre << endl;
    }
}


// Name: Shakur OuroGouni
// Project: Book Catalog (Team Overbooked)
// Program: search_sort.cpp (searching and sorting books)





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


// save-load - Saving and loading the catalog
// Written with help from claude.ai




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


//Main The Main Menu
//Creator: Blake Bonnick

// space just incase to add more includes later


static void printMenu() {
     cout << "\nBook Catalog (Overbooked)\n"
         << "1. Add a book\n"
         << "2. View all books\n"
         << "3. Search for a book\n"
         << "4. Sort the books\n"
         << "5. Delete a book\n"
         << "6. Save\n"
         << "7. Save and exit\n"
         << "Choose an option (1-7): ";
}

int getMenuChoice() {
    int choice;                                            // the number the user types
 
    do {                                                   // do...while: the menu always shows at least once
        printMenu();                                        // show the menu every pass
        cin >> choice;                                     // try to read a number
 
        if (cin.eof()) {                                   // input was closed (Ctrl+D on Mac/Linux, Ctrl+Z on Windows)
            return 7;                                      // nothing more to read, so save and exit
        }
 
        if (cin.fail()) {                                  // the user typed letters or symbols, not a number
            cin.clear();                                   // reset cin's error state
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // throw away the bad text
            choice = 0;                                    // 0 is not a valid option, so the loop repeats
        } else {                                           // a number was read
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // throw away the leftover Enter key
        }                                                  // (otherwise getline in addBook reads an empty title)
 
        if (choice < 1 || choice > 7) {                    // not one of the menu options
            cout << "Invalid choice, try again." << endl;  // tell the user and loop again
        }
 
    } while (choice < 1 || choice > 7);                    // repeat until the choice is 1 to 7
 
    return choice;                                         // a valid choice, safe to use
}
 
int main() {
    vector<Book> books;                                    // the one list of books every function shares
    int choice;                                            
 
   if (loadBooks(books)) {
        cout << "Loaded " << books.size() << " books from " << DATA_FILE << endl;
    }
    else {
        cout << "No saved books found. Starting a new catalog.\n";
    }

    // keep showing the menu
    do {
        choice = getMenuChoice();

        if (choice == 1) {
            addBook(books);
        }
        else if (choice == 2) {
            displayBooks(books);
        }
        else if (choice == 3) {
            searchBooks(books);
        }
        else if (choice == 4) {
            sortBooks(books);
        }
        else if (choice == 5) {
            deleteBook(books);
        }
        else if (choice == 6) {
            if (saveBooks(books)) {
                cout << "Books saved!\n";
            }
            else {
                cout << "Could not save books.\n";
            }
        }
        else if (choice == 7) {
            if (saveBooks(books)) {
                cout << "Books saved. Goodbye!\n";
            }
            else {
                cout << "Could not save books.\n";
            }
        }

    } while (choice != 7);

    return 0;
}
