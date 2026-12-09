//Main The Main Menu
//Creator: Blake Bonnick

#include <iostream>
#include <string>
#include <vector>
#include <limits>   // numeric_limits, used to clear bad input
#include "book.h"   // Book struct + Nazir's function declarations
// space just incase to add more includes later

using namespace std;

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
        cout << "Choose an option (1-7): ";                // prompt the user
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