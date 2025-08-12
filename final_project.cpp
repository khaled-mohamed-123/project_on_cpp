
#include <iostream>
#include <string>
#include <fstream>
using namespace std;

const int MAX_BOOKS = 100;
string titles[MAX_BOOKS];
string authors[MAX_BOOKS];
int years[MAX_BOOKS];
int bookCount = 0;

const string FILE_PATH = "F:\\\\programing\\\\cpp\\\\final_project.csv";    //file path (csv)

void displayMenu();
void addBook();
void listBooks();
void searchBook();
void deleteBook();
void countBooksByAuthor();
void saveBooksToFile();
void loadBooksFromFile();

int main() {
    loadBooksFromFile(); 

    int choice;
    do {
        displayMenu();
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch(choice) {
            case 1: addBook(); break;
            case 2: listBooks(); break;
            case 3: searchBook(); break;
            case 4: deleteBook(); break;
            case 5: countBooksByAuthor(); break;
            case 6:
                cout << "Exiting program. Goodbye!\n";
                break;
            default: cout << "Invalid choice. Please try again.\n";
        }
    } while(choice != 6);

    return 0;
}

void displayMenu() {
    cout << "\n=== ADD YOUR BOOK ===\n";
    cout << "1. Add a new book\n";
    cout << "2. List all books\n";
    cout << "3. Search for a book by title\n";
    cout << "4. Delete a book by title\n";
    cout << "5. Count books by author\n";
    cout << "6. Exit\n";
}

void saveBooksToFile() {
    ofstream file(FILE_PATH);
    if (!file) {
        cout << "Error saving file!\n";
        return;
    }
    file << "Title,Author,Year\n"; 
    for (int i = 0; i < bookCount; i++) {
        file << titles[i] << "," << authors[i] << "," << years[i] << "\n";
    }
    file.close();
}

void loadBooksFromFile() {
    ifstream file(FILE_PATH);
    if (!file) {
        return; 
    }
    string line;
    bookCount = 0;
    getline(file, line);
    while (getline(file, line) && bookCount < MAX_BOOKS) {
        size_t firstComma = line.find(',');
        size_t secondComma = line.find(',', firstComma + 1);

        if (firstComma != string::npos && secondComma != string::npos) {
            titles[bookCount] = line.substr(0, firstComma);
            authors[bookCount] = line.substr(firstComma + 1, secondComma - (firstComma + 1));
            years[bookCount] = stoi(line.substr(secondComma + 1));
            bookCount++;
        }
    }
    file.close();
}

void addBook() {
    if(bookCount >= MAX_BOOKS) {
        cout << "Bookshelf is full! Cannot add more books.\n";
        return;
    }
    cout << "Enter book title: ";
    getline(cin, titles[bookCount]);
    cout << "Enter author: ";
    getline(cin, authors[bookCount]);
    cout << "Enter publication year: ";
    cin >> years[bookCount];
    cin.ignore();

    bookCount++;

    ofstream file(FILE_PATH, ios::app);
    if (!file) {
        cout << "Error saving file!\n";
        return;
    }
    if (bookCount == 1) {
        file << "Title,Author,Year\n"; 
    }

    file << titles[bookCount - 1] << "," 
         << authors[bookCount - 1] << ","
         << years[bookCount - 1] << "\n";
    file.close();

    cout << "Book added successfully!\n";
}

void listBooks() {
    if(bookCount == 0) {
        cout << "The bookshelf is empty.\n";
        return;
    }
    cout << "\n--- Bookshelf Contents ---\n";
    for(int i = 0; i < bookCount; i++) {
        cout << i+1 << ". " << titles[i] << " by " << authors[i]
             << " (" << years[i] << ")\n";
    }
}

void searchBook() {
    if(bookCount == 0) {
        cout << "The bookshelf is empty.\n";
        return;
    }
    string searchTitle;
    cout << "Enter the book title to search: ";
    getline(cin, searchTitle);
    bool found = false;
    for(int i = 0; i < bookCount; i++) {
        if(titles[i] == searchTitle) {
            cout << "Found: " << titles[i] << " by " << authors[i]
                 << " (" << years[i] << ")\n";
            found = true;
            break;
        }
    }
    if(!found) {
        cout << "Book not found in the bookshelf.\n";
    }
}

void deleteBook() {
    if(bookCount == 0) {
        cout << "The bookshelf is empty.\n";
        return;
    }
    string deleteTitle;
    cout << "Enter the book title to delete: ";
    getline(cin, deleteTitle);
    bool found = false;
    for(int i = 0; i < bookCount; i++) {
        if(titles[i] == deleteTitle) {
            for(int j = i; j < bookCount - 1; j++) {
                titles[j] = titles[j+1];
                authors[j] = authors[j+1];
                years[j] = years[j+1];
            }
            bookCount--;
            saveBooksToFile();
            found = true;
            cout << "Book deleted successfully!\n";
            break;
        }
    }
    if(!found) {
        cout << "Book not found in the bookshelf.\n";
    }
}

void countBooksByAuthor() {
    if(bookCount == 0) {
        cout << "The bookshelf is empty.\n";
        return;
    }
    string authorName;
    cout << "Enter author's name: ";
    getline(cin, authorName);
    int count = 0;
    for(int i = 0; i < bookCount; i++) {
        if(authors[i] == authorName) {
            count++;
        }
    }
    cout << "Number of books by " << authorName << ": " << count << "\n";
}



