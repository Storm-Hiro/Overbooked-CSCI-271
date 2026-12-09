#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

// Maximum number of books
const int MAX_BOOKS = 100;

// Parallel arrays
string bookTitles[MAX_BOOKS];
int quantities[MAX_BOOKS];
double prices[MAX_BOOKS];

int bookCount = 0;

// FUNCTION 1: ADD BOOK
void addBook(string titles[], int quantities[],
             double prices[], int &count)
{
    if (count >= MAX_BOOKS)
    {
        cout << "Inventory is full!" << endl;
        return;
    }

    cin.ignore(1000, '\n');

    cout << "Enter book title: ";
    getline(cin, titles[count]);

    cout << "Enter quantity: ";
    cin >> quantities[count];

    cout << "Enter book price: $";
    cin >> prices[count];

    if (quantities[count] < 0 || prices[count] < 0)
    {
        cout << "Invalid quantity or price. Book not added."
             << endl;
        return;
    }

    count++;

    cout << "Book added successfully!" << endl;
}

// FUNCTION 2: DISPLAY ALL BOOKS
void displayBooks(const string titles[],
                  const int quantities[],
                  const double prices[],
                  int count)
{
    if (count == 0)
    {
        cout << "No books in inventory." << endl;
        return;
    }

    cout << "\n===== BOOK INVENTORY =====" << endl;

    for (int i = 0; i < count; i++)
    {
        cout << "\nBook #" << i + 1 << endl;
        cout << "Title: " << titles[i] << endl;
        cout << "Quantity: " << quantities[i] << endl;
        cout << "Price: $" << fixed << setprecision(2)
             << prices[i] << endl;
    }
}

// FUNCTION 3: LOAD BOOKS FROM FILE
void loadBooks(string titles[], int quantities[],
               double prices[], int &count)
{
    ifstream inFile;
    inFile.open("books.txt");

    if (!inFile.is_open())
    {
        cout << "No saved inventory found. Starting empty."
             << endl;
        return;
    }

    while (count < MAX_BOOKS && getline(inFile, titles[count]))
    {
        if (titles[count].empty())
            continue;

        if (!(inFile >> quantities[count] >> prices[count]))
            break;

        inFile.ignore(1000, '\n');

        count++;
    }

    inFile.close();

    cout << count << " books loaded from file." << endl;
}

// FUNCTION 4: SAVE BOOKS TO FILE
void saveBooks(const string titles[],
               const int quantities[],
               const double prices[],
               int count)
{
    ofstream outFile;
    outFile.open("books.txt");

    if (!outFile.is_open())
    {
        cout << "Error: Could not save inventory." << endl;
        return;
    }

    for (int i = 0; i < count; i++)
    {
        outFile << titles[i] << endl;
        outFile << quantities[i] << " "
                << prices[i] << endl;
    }

    outFile.close();

    cout << "Inventory saved successfully!" << endl;
}

// MAIN FUNCTION
int main()
{
    int choice;

    // Load previously saved books
    loadBooks(bookTitles, quantities, prices, bookCount);

    do
    {
        cout << "\n===== LIBRARY INVENTORY SYSTEM =====" << endl;
        cout << "1. Add Book" << endl;
        cout << "2. Display All Books" << endl;
        cout << "3. Exit and Save" << endl;
        cout << "Enter your choice: ";

        cin >> choice;

        switch (choice)
        {
            case 1:
                addBook(bookTitles, quantities,
                        prices, bookCount);
                break;

            case 2:
                displayBooks(bookTitles, quantities,
                             prices, bookCount);
                break;

            case 3:
                saveBooks(bookTitles, quantities,
                          prices, bookCount);
                cout << "Exiting program..." << endl;
                break;

            default:
                cout << "Invalid choice. Try again."
                     << endl;
        }

    } while (choice != 3);

    return 0;
}
