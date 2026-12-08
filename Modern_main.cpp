#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
using namespace std;

struct book {
    string title = "";
    string author = "";
    int id = 0;
    bool isAvailable = true;
};

// Function declarations
book build_New_Book(vector<book>&, int&);
bool add_New_Book(vector<book>&, int&);
bool update_Book(vector<book>&, int);
bool remove_Book(vector<book>&, int);
pair<bool, bool> borrow_Book(vector<book>&, int);
bool return_Book(vector<book>&, int);
void display_All_Books(vector<book>&);
void display_Book_Info(vector<book>&, int);
bool answer_validator(string, string);
book* findBookIfExists(vector<book>&, int);

// Safe integer input
int getInt() {
    string input;
    while (true) {
        getline(cin, input);
        try {
            return stoi(input);
        }
        catch (...) {
            cout << "Invalid input! Please enter a number: ";
        }
    }
}


int main() {
    vector<book> Books;
    int globalSharedID = 0;


    while (true) {
        system("cls");
        cout << "Welcome To Library System!\n";
        cout << "\n1- Add book\n";
        cout << "2- Update book\n";
        cout << "3- Remove book\n";
        cout << "4- Borrow book\n";
        cout << "5- Return book\n";
        cout << "6- Display all books\n";
        cout << "7- Exit\n";

        int user_choice = getInt();

        switch (user_choice) {
        case 1:
            if (add_New_Book(Books, globalSharedID))
                cout << "Book added successfully.\n";
            else
                cout << "Cancelled.\n";
            break;
        case 2:
            cout << "\nEnter book's ID to update: ";
            user_choice = getInt();
            update_Book(Books, user_choice);
            break;
        case 3:
            system("cls");
            cout << "Enter book's ID to remove: ";
            user_choice = getInt();
            if (remove_Book(Books, user_choice)) {
                cout << "Book removed successfully.\n";
                system("pause");
            }
            else {
                cout << "Book's ID not found.\n";
                system("pause");
            }
            break;
        case 4: {
            system("cls");
            cout << "Enter book's ID to borrow: ";
            user_choice = getInt();
            auto result = borrow_Book(Books, user_choice);
            if (result.first && result.second) {
                cout << "Book borrowed successfully.\n";
                system("pause");
            }
            else if (result.first && !result.second)
            {
                display_Book_Info(Books, user_choice);
                cout << "Book found but not avaiable for borrowing.\n";
                system("pause");
            }
            else {
                cout << "Book not found.\n";
                system("pause");
            }
            break;
        }
        case 6:
            display_All_Books(Books);
            break;

        case 7:
            return 0;

        default:
            cout << "Invalid option.\n";
        }
    }
}


bool answer_validator(string answer = "", string targetString = "") {
    if (!answer.empty()) {
        transform(answer.begin(), answer.end(), answer.begin(), ::tolower);
        transform(targetString.begin(), targetString.end(), targetString.begin(), ::tolower);

        return (answer == targetString ||
            answer == string(1, targetString[0]));
    }
    return false;
}

book build_New_Book(vector<book>&, int& globalID) {
    book newBook;

    globalID += 1;

    while (true) {
        system("cls");
        cout << "This book's id is: " << globalID << endl;
        cout << "Enter book's data:\nType (Cancel) at any moment to cancel.\n";
        cout << "Enter Book's Title: ";
        getline(cin, newBook.title);

        if (answer_validator(newBook.title, "Cancel")) {
            globalID -= 1;
            return book{};
        }

        if (newBook.title.empty()) {
            cout << "Title cannot be empty.\n";
            continue;
        }

        cout << "Enter Book's Author: ";
        getline(cin, newBook.author);

        if (answer_validator(newBook.author, "Cancel")) {
            globalID -= 1;
            return book{};
        }

        if (newBook.author.empty()) {
            cout << "Author cannot be empty.\n";
            continue;
        }

        break;
    }

    newBook.id = globalID;
    return newBook;
}

bool add_New_Book(vector<book>& books, int& globalID) {
    book newBookToAdd = build_New_Book(books, globalID);

    if (!newBookToAdd.title.empty() && !newBookToAdd.author.empty()) {
        books.push_back(newBookToAdd);
        return true;
    }
    return false;
}

bool update_Book(vector<book>& books, int id) {
    for (auto& item : books) {
        if (item.id == id) {

            while (true) {
                system("cls");
                cout << "\n";
                display_Book_Info(books, id);
                cout << "\nSelect option:\n";
                cout << "1- Update Title\n";
                cout << "2- Update Author\n";
                cout << "3- Update Availability\n";
                cout << "4- Finish Updating\n";

                int choice = getInt();

                switch (choice) {
                case 1:
                    cout << "Enter new title: ";
                    getline(cin, item.title);
                    cout << "Title updated.\n";
                    break;

                case 2:
                    cout << "Enter new author: ";
                    getline(cin, item.author);
                    cout << "Author updated.\n";
                    break;

                case 3: {
                    while (true) {
                        cout << "Is the book available? (Yes/No): ";
                        string ans;
                        getline(cin, ans);

                        if (answer_validator(ans, "Yes")) {
                            item.isAvailable = true;
                            break;
                        }
                        else if (answer_validator(ans, "No")) {
                            item.isAvailable = false;
                            break;
                        }
                        else {
                            cout << "Invalid input!\n";
                        }
                    }
                    cout << "Availability updated.\n";
                    break;
                }
                case 4:
                    return false;
                    break;

                default:
                    cout << "Invalid choice.\n";
                    return false;
                }
            }


            cout << "Book updated successfully!\n";
            display_Book_Info(books, id);
            return true;
        }
    }

    cout << "Book not found.\n";
    system("pause");
    return false;
}

void display_All_Books(vector<book>& books) {
    system("cls");
    if (books.empty()) {
        cout << "No books in system.\n";
        system("Pause");
        return;
    }

    for (book& item : books) {
        cout << "==============================\n";
        cout << "Book " << item.id << " Info:\n";
        cout << "Title: " << item.title << "\n";
        cout << "Author: " << item.author << "\n";
        cout << "ID: " << item.id << "\n";
        cout << "Available: " << (item.isAvailable ? "Yes" : "No") << "\n";
    }
    cout << "==============================\n";
    system("Pause");
}

void display_Book_Info(vector<book>& books, int targetID) {
    system("cls");
    for (book& item : books) {
        if (item.id == targetID) {
            cout << "Book Info:\n";
            cout << "Title: " << item.title << "\n";
            cout << "Author: " << item.author << "\n";
            cout << "ID: " << item.id << "\n";
            cout << "Available: " << (item.isAvailable ? "Yes" : "No") << "\n";
            return;
        }
    }
    cout << "Book not found.\n";
    system("pause");
}

bool remove_Book(vector<book>& books, int targetBookID) {
    for (auto book = books.begin(); book != books.end(); book++) {
        if (book->id == targetBookID)
        {
            // shift all subsequent id down by 1
            for (auto nextBook = book+1; nextBook != books.end(); nextBook++) {
                nextBook->id--;
            }
            books.erase(book);
            return true;
        }
    }
    return false;
}

pair<bool,bool> borrow_Book(vector<book>& books, int targetID) {
    struct BookStatus {
        bool isFound = false;
        bool isAvailable = false;
    };
    BookStatus status;
    book* bookPtr = findBookIfExists(books, targetID);
    if (bookPtr != nullptr)
    {
        status.isFound = true;
        if (bookPtr->isAvailable)
        {

            display_Book_Info(books, targetID);
            status.isAvailable = true;
            bookPtr->isAvailable = false;
            return {status.isFound, status.isAvailable};
        }
        else
        {

            display_Book_Info(books, targetID);
            status.isAvailable = false;
            return { status.isFound, status.isAvailable };
        }
    }
    return { status.isFound, status.isAvailable };
}
bool return_Book(vector<book>&, int) {

}

book* findBookIfExists(vector<book>& books, int targetID) {
    for (auto& book : books) {
        if (book.id == targetID)
        {
            return &book;
        }
    }
    return nullptr;
}