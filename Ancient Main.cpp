#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

const int MAX_BOOKS = 1000;

int getInt();

bool answer_validator(string answer, string target);

int  findBookIndex(int* ids, int targetID, int currentSize);

bool add_Book(int& currentSize, int maxBooks, int& globalID, string* titles, string* authors, int* ids, bool* availability);

void display_Book(int index, string* titles, string* authors, int* ids, bool* availability);

void display_All(int currentSize, string* titles, string* authors, int* ids, bool* availability);

bool update_Book(int id, int currentSize, string* titles, string* authors, int* ids, bool* availability);

bool remove_Book(int id, int& currentSize, int& globalids, string* titles, string* authors, int* ids, bool* availability);

pair<bool, bool> borrow_Book(int id, int currentSize, string* titles, string* authors, int* ids, bool* availability);

pair<bool, bool> return_Book(int id, int currentSize, string* titles, string* authors, int* ids, bool* availability);


int main() {
    string*  titles = new string[MAX_BOOKS];
    string*  authors = new string[MAX_BOOKS];
    int*     ids = new int[MAX_BOOKS];
    bool*    availability = new bool[MAX_BOOKS];
    int     currentSize = 0;
    int     globalID = 0;

    while (true) {
        system("cls");
        cout << "===== Library System =====\n";
        cout << "1- Add Book\n";
        cout << "2- Update Book\n";
        cout << "3- Remove Book\n";
        cout << "4- Borrow Book\n";
        cout << "5- Return Book\n";
        cout << "6- Display All\n";
        cout << "7- Exit\n";

        int user_choice = getInt();

        switch (user_choice) {
        case 1:
            if (add_Book(currentSize, MAX_BOOKS, globalID, titles, authors, ids, availability)) {
                cout << "====================\n";
                display_Book(currentSize - 1, titles, authors, ids, availability);
                cout << "====================\n";
                cout << "Book added successfully.\n";
                system("pause");
            }
            break;
        case 2:
            if (currentSize > 0)
            {
                display_All(currentSize, titles, authors, ids, availability);
                cout << "\nEnter book's ID to update: ";
                user_choice = getInt();
                update_Book(user_choice, currentSize, titles, authors, ids, availability);
            }
            else
            {
                system("cls");
                cout << "Library have no books yet.\n";
                system("pause");
            }
            break;
        case 3:
            if (currentSize > 0)
            {
                display_All(currentSize, titles, authors, ids, availability);
                cout << "\nEnter book's ID to remove: ";
                user_choice = getInt();
                if (remove_Book(user_choice, currentSize, globalID, titles, authors, ids, availability)) {
                    display_All(currentSize, titles, authors, ids, availability);
                    cout << "Book removed successfully.\n";
                    system("pause");
                }
                else {
                    cout << "Book's ID not found.\n";
                    system("pause");
                }
            }
            else
            {
                system("cls");
                cout << "Library have no books yet.\n";
                system("pause");
            }
            break;
        case 4: {

            if (currentSize > 0)
            {
                display_All(currentSize, titles, authors, ids, availability);
                cout << "Enter book's ID to borrow: ";
                user_choice = getInt();
                auto result = borrow_Book(user_choice, currentSize, titles, authors, ids, availability);
                if (result.first && result.second) {
                    display_All(currentSize, titles, authors, ids, availability);
                    cout << "Book borrowed successfully.\n";
                    system("pause");
                }
                else if (result.first && !result.second)
                {
                    cout << "Book found but not avaiable for borrowing.\n";
                    system("pause");
                }
                else {
                    cout << "Book not found.\n";
                    system("pause");
                }
            }
            else
            {
                system("cls");
                cout << "Library have no books yet.\n";
                system("pause");
            }
            break;
        }
        case 5: {
            if (currentSize > 0)
            {
                display_All(currentSize, titles, authors, ids, availability);
                cout << "Enter book's ID to return: ";
                user_choice = getInt();
                auto result = return_Book(user_choice, currentSize, titles, authors, ids, availability);
                if (result.first && result.second) {
                    display_All(currentSize, titles, authors, ids, availability);
                    cout << "Book returned successfully.\n";
                    system("pause");
                }
                else if (result.first && !result.second)
                {
                    //display_Book(currentSize - 1, titles, authors, ids, availability);
                    cout << "Book found but not borrowed to return.\n";
                    system("pause");
                }
                else {
                    cout << "Book not found.\n";
                    system("pause");
                }
            }
            else
            {
                system("cls");
                cout << "Library have no books yet.\n";
                system("pause");
            }
            break;
        }
        case 6:
            display_All(currentSize, titles, authors, ids, availability);
            system("pause");
            break;

        case 7:
            delete[] titles;
            delete[] authors;
            delete[] ids;
            delete[] availability;
            return 0;
            break;

        default:
            cout << "Invalid option.\n";
            break;
        }
    }

    delete[] titles;
    delete[] authors;
    delete[] ids;
    delete[] availability;
    return 0;
}



int getInt() {
    string input;
    while (true) {
        getline(cin, input);
        try {
            return stoi(input);
        }
        catch (...) {
            cout << "Invalid input! Enter a number: ";
        }
    }
}

bool answer_validator(string answer, string target) {
    transform(answer.begin(), answer.end(), answer.begin(), ::tolower);
    transform(target.begin(), target.end(), target.begin(), ::tolower);

    return (answer == target || answer == string(1, target[0]));
}

int findBookIndex(int* ids, int targetID, int currentSize) {
    for (int i = 0; i < currentSize; i++) {
        if (ids[i] == targetID)
            return i;
    }
    return -1;
}

bool add_Book(int& currentSize, int maxBooks, int& globalID, string* titles, string* authors, int* ids, bool* availability) {
    if (currentSize >= maxBooks) {
        cout << "Library is full.\n";
        return false;
    }

    string title, author;

    cout << "Enter Title (or Cancel/Empty): ";
    getline(cin, title);
    if (title.empty() || answer_validator(title, "Cancel")) {
        cout << "Title input Cancelled.\n";
        system("pause");
        return false;
    }

    cout << "Enter Author (or Cancel/Empty): ";
    getline(cin, author);
    if (author.empty() || answer_validator(author, "Cancel")) {
        cout << "Author input Cancelled.\n";
        system("pause");
        return false;
    }

    globalID++;

    titles[currentSize] = title;
    authors[currentSize] = author;
    ids[currentSize] = globalID;
    availability[currentSize] = true;

    currentSize++;
    return true;
}

void display_Book(int index, string* titles, string* authors, int* ids, bool* availability) {
    cout << "Book Info:\n";
    cout << "ID: " << ids[index] << "\n";
    cout << "Title: " << titles[index] << "\n";
    cout << "Author: " << authors[index] << "\n";
    cout << "Available: " << (availability[index] ? "Yes" : "No") << "\n";
}

void display_All(int currentSize, string* titles, string* authors, int* ids, bool* availability) {
    system("cls");
    if (currentSize == 0) {
        cout << "No books available.\n";
        return;
    }

    for (int i = 0; i < currentSize; i++) {
        cout << "====================\n";
        display_Book(i, titles, authors, ids, availability);
    }
    cout << "====================\n";
}

bool update_Book(int id, int currentSize, string* titles, string* authors, int* ids, bool* availability) {
    int index = findBookIndex(ids, id, currentSize);

    if (index == -1) {
        cout << "Book not found.\n";
        system("pause");
        return false;
    }

    while (true) {
        system("cls");
        display_Book(index, titles, authors, ids, availability);

        cout << "\n1- Update Title\n";
        cout << "2- Update Author\n";
        cout << "3- Update Availability\n";
        cout << "4- Exit\n";

        int choice = getInt();
        string tmpInput = "";

        switch (choice)
        {
        case 1:
            cout << "New Title (or Cancel/Empty): ";
            getline(cin, tmpInput);
            if (tmpInput.empty() || answer_validator(tmpInput, "Cancel")) {
                cout << "Title updating cancelled.\n";
                system("pause");
            }
            else
            {
                titles[index] = tmpInput;
                cout << "Title Updated.\n";
                system("pause");
            }
            break;
        case 2:
            cout << "New Author (or Cancel/Empty): ";
            getline(cin, tmpInput);
            if (tmpInput.empty() || answer_validator(tmpInput, "Cancel")) {
                cout << "Author updating cancelled.\n";
                system("pause");
            }
            else
            {
                authors[index] = tmpInput;
                cout << "Author Updated.\n";
                system("pause");
            }
            break;
        case 3:
            cout << "New Availability : Yes/No or Y/N or Cancel/Empty: ";
            getline(cin, tmpInput);
            if (tmpInput.empty() || answer_validator(tmpInput, "Cancel")) {
                cout << "Availability updating cancelled.\n";
                system("pause");
            }
            else
            {
                availability[index] = answer_validator(tmpInput, "Yes") ? true : false;
                cout << "Availability Updated.\n";
                system("pause");
            }
            break;
        case 4:
            return true;
            break;
        default:
            break;
        }
    }
}

bool remove_Book(int id, int& currentSize, int& globalids, string* titles, string* authors, int* ids, bool* availability) {
    int index = findBookIndex(ids, id, currentSize);

    if (index == -1)
        return false;

    for (int i = index; i < currentSize - 1; i++) {
        titles[i] = titles[i + 1];
        authors[i] = authors[i + 1];
        ids[i] = ids[i + 1];
        availability[i] = availability[i + 1];
    }

    currentSize--;
    //globalids--;
    return true;
}

pair<bool, bool> borrow_Book(int id, int currentSize, string* titles, string* authors, int* ids, bool* availability) {
    int index = findBookIndex(ids, id, currentSize);

    if (index == -1)
        return { false, false };

    if (!availability[index])
        return { true, false };

    availability[index] = false;
    return { true, true };
}

pair<bool, bool> return_Book(int id, int currentSize, string* titles, string* authors, int* ids, bool* availability) {
    int index = findBookIndex(ids, id, currentSize);

    if (index == -1)
        return { false, false };

    if (availability[index])
        return { true, false };

    availability[index] = true;
    return { true, true };
}
