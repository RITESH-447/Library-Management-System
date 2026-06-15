#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

class Book
{
public:
    int bookId;
    string title;
    string author;
    bool issued;
};

const string FILE_NAME = "library.txt";

// Load books from file
vector<Book> loadBooks()
{
    vector<Book> books;
    ifstream file(FILE_NAME);

    Book b;

    while (file >> b.bookId)
    {
        file.ignore();
        getline(file, b.title);
        getline(file, b.author);
        file >> b.issued;
        file.ignore();

        books.push_back(b);
    }

    file.close();
    return books;
}

// Save books to file
void saveBooks(vector<Book>& books)
{
    ofstream file(FILE_NAME);

    for (const auto& b : books)
    {
        file << b.bookId << endl;
        file << b.title << endl;
        file << b.author << endl;
        file << b.issued << endl;
    }

    file.close();
}

bool bookExists(int id, const vector<Book>& books)
{
    for (const auto& b : books)
    {
        if (b.bookId == id)
            return true;
    }
    return false;
}

void addBook()
{
    vector<Book> books = loadBooks();
    Book b;

    cout << "Enter Book ID: ";
    cin >> b.bookId;

    if (bookExists(b.bookId, books))
    {
        cout << "Book ID already exists!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Title: ";
    getline(cin, b.title);

    cout << "Enter Author: ";
    getline(cin, b.author);

    b.issued = false;

    books.push_back(b);
    saveBooks(books);

    cout << "Book Added Successfully!\n";
}

void displayBooks()
{
    vector<Book> books = loadBooks();

    if (books.empty())
    {
        cout << "No Books Found!\n";
        return;
    }

    for (const auto& b : books)
    {
        cout << "\nBook ID : " << b.bookId;
        cout << "\nTitle   : " << b.title;
        cout << "\nAuthor  : " << b.author;
        cout << "\nStatus  : "
             << (b.issued ? "Issued" : "Available");
        cout << "\n---------------------------\n";
    }
}

void searchByTitle()
{
    vector<Book> books = loadBooks();

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string title;
    cout << "Enter Title: ";
    getline(cin, title);

    bool found = false;

    for (const auto& b : books)
    {
        if (b.title == title)
        {
            cout << "\nBook Found\n";
            cout << "ID     : " << b.bookId << endl;
            cout << "Author : " << b.author << endl;
            cout << "Status : "
                 << (b.issued ? "Issued" : "Available")
                 << endl;
            found = true;
        }
    }

    if (!found)
        cout << "Book Not Found!\n";
}

void searchByAuthor()
{
    vector<Book> books = loadBooks();

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string author;
    cout << "Enter Author: ";
    getline(cin, author);

    bool found = false;

    for (const auto& b : books)
    {
        if (b.author == author)
        {
            cout << "\nBook ID : " << b.bookId;
            cout << "\nTitle   : " << b.title;
            cout << "\n-------------------\n";
            found = true;
        }
    }

    if (!found)
        cout << "No Books Found!\n";
}

void issueBook()
{
    vector<Book> books = loadBooks();

    int id;
    cout << "Enter Book ID: ";
    cin >> id;

    bool found = false;

    for (auto& b : books)
    {
        if (b.bookId == id)
        {
            if (b.issued)
            {
                cout << "Book Already Issued!\n";
                return;
            }

            b.issued = true;
            found = true;
            break;
        }
    }

    if (found)
    {
        saveBooks(books);
        cout << "Book Issued Successfully!\n";
    }
    else
    {
        cout << "Book Not Found!\n";
    }
}

void returnBook()
{
    vector<Book> books = loadBooks();

    int id;
    cout << "Enter Book ID: ";
    cin >> id;

    bool found = false;

    for (auto& b : books)
    {
        if (b.bookId == id)
        {
            if (!b.issued)
            {
                cout << "Book Already Available!\n";
                return;
            }

            b.issued = false;
            found = true;
            break;
        }
    }

    if (found)
    {
        saveBooks(books);
        cout << "Book Returned Successfully!\n";
    }
    else
    {
        cout << "Book Not Found!\n";
    }
}

int main()
{
    int choice;

    do
    {
        cout << "\n===== LIBRARY MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Search By Title\n";
        cout << "4. Search By Author\n";
        cout << "5. Issue Book\n";
        cout << "6. Return Book\n";
        cout << "7. Exit\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchByTitle(); break;
            case 4: searchByAuthor(); break;
            case 5: issueBook(); break;
            case 6: returnBook(); break;
            case 7: cout << "Thank You!\n"; break;
            default: cout << "Invalid Choice!\n";
        }

    } while (choice != 7);

    return 0;
}