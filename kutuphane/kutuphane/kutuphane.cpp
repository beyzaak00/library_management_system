#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

// Book Class
class Book {
private:
    int id;
    string title;
    string author;
    bool isBorrowed;

public:
    void setBookDetails(int bookID, string bookTitle, string bookAuthor, bool status) {
        id = bookID;
        title = bookTitle;
        author = bookAuthor;
        isBorrowed = status;
    }

    void display() {
        cout << "ID: " << id
            << " | Title: " << title
            << " | Author: " << author
            << " [" << (isBorrowed ? "Borrowed" : "Available") << "]" << endl;
    }

    void borrowBook() { isBorrowed = true; }
    void returnBook() { isBorrowed = false; }
    bool isAvailable() { return !isBorrowed; }
    int getID() { return id; }

    string getSaveFormat() {
        stringstream ss;
        ss << id << "," << title << "," << author << "," << (isBorrowed ? 1 : 0);
        return ss.str();
    }
};

// Library Class
class Library {
private:
    Book bookCatalog[50];
    int bookCount;
    string bookFileName;

public:
    Library(string filename) {
        bookFileName = filename;
        bookCount = 0;
        loadBooksFromFile();
    }

    void loadBooksFromFile() {
        ifstream file(bookFileName);
        if (!file) {
            cout << "Warning: No file found, starting with empty library." << endl;
            return;
        }

        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string idStr, title, author, statusStr;

            getline(ss, idStr, ',');
            getline(ss, title, ',');
            getline(ss, author, ',');
            getline(ss, statusStr, ',');

            int id = stoi(idStr);
            bool status = (statusStr == "1");

            bookCatalog[bookCount].setBookDetails(id, title, author, status);
            bookCount++;
        }

        file.close();
    }

    void saveBooksToFile() {
        ofstream file(bookFileName);
        if (!file) {
            cout << "Error: Could not open file for saving!" << endl;
            return;
        }

        for (int i = 0; i < bookCount; i++) {
            file << bookCatalog[i].getSaveFormat() << endl;
        }

        file.close();
    }

    void listAllBooks() {
        cout << "\n Library Catalog " << endl;
        if (bookCount == 0) {
            cout << "No books available." << endl;
            return;
        }

        for (int i = 0; i < bookCount; i++) {
            bookCatalog[i].display();
        }
    }

    void borrowBook(int bookID) {
        for (int i = 0; i < bookCount; i++) {
            if (bookCatalog[i].getID() == bookID) {
                if (bookCatalog[i].isAvailable()) {
                    bookCatalog[i].borrowBook();
                    cout << "Book borrowed successfully!" << endl;
                }
                else {
                    cout << "Error: Book is already borrowed." << endl;
                }
                return;
            }
        }
        cout << "Error: Book not found." << endl;
    }

    void returnBook(int bookID) {
        for (int i = 0; i < bookCount; i++) {
            if (bookCatalog[i].getID() == bookID) {
                if (!bookCatalog[i].isAvailable()) {
                    bookCatalog[i].returnBook();
                    cout << "Book returned successfully!" << endl;
                }
                else {
                    cout << "Error: Book was not borrowed." << endl;
                }
                return;
            }
        }
        cout << "Error: Book not found." << endl;
    }

    //Add Book
    void addBook() {
        if (bookCount >= 50) {
            cout << "Error: Library is full, cannot add more books." << endl;
            return;
        }

        int newID;
        string title, author;

        cout << "Enter new Book ID: ";
        cin >> newID;
        cin.ignore(); // buffer temizliği

        // ID kontrolü
        for (int i = 0; i < bookCount; i++) {
            if (bookCatalog[i].getID() == newID) {
                cout << "Error: A book with this ID already exists." << endl;
                return;
            }
        }

        cout << "Enter Book Title: ";
        getline(cin, title);
        cout << "Enter Author Name: ";
        getline(cin, author);

        bookCatalog[bookCount].setBookDetails(newID, title, author, false);
        bookCount++;

        //Dosyaya anında ekleme (append modunda)
        ofstream file(bookFileName, ios::app);
        if (file) {
            file << newID << "," << title << "," << author << ",0" << endl;
            file.close();
        }

        cout << "Book added successfully!" << endl;
    }
};

// Main Function
int main() {
    Library myLibrary("..\\..\\..\\..\\Desktop\\Library Management\\books.txt");

    int choice;
    do {
        cout << "\n***** Library Management Menu *****" << endl;
        cout << "1. List All Books" << endl;
        cout << "2. Borrow a Book" << endl;
        cout << "3. Return a Book" << endl;
        cout << "4. Save and Exit" << endl;
        cout << "5. Add a New Book" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            myLibrary.listAllBooks();
            break;
        case 2: {
            int id;
            cout << "Enter Book ID to borrow: ";
            cin >> id;
            myLibrary.borrowBook(id);
            break;
        }
        case 3: {
            int id;
            cout << "Enter Book ID to return: ";
            cin >> id;
            myLibrary.returnBook(id);
            break;
        }
        case 4:
            cout << "Saving changes... Goodbye!" << endl;
            myLibrary.saveBooksToFile();
            break;
        case 5:
            myLibrary.addBook();
            break;
        default:
            cout << "Invalid choice. Try again." << endl;
        }

    } while (choice != 4);

    return 0;
}
