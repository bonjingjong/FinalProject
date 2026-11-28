#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

    const int MAX = 50;

        string title[MAX];
        string author[MAX];

    int stock[MAX][2];

    int count = 0;

    void addBook() {
        if (count == MAX) {
            cout << "Library is full!\n";
        return;
    }
    cout << "Enter title : ";
    getline(cin, title[count]);
    cout << "Enter author: ";
    getline(cin, author[count]);
    cout << "Enter number of copies: ";
    cin >> stock[count][0];
    cin.ignore();
    stock[count][1] = 0;
    count++;
    cout << "Book added!\n";
}

    void viewBooks() {
        if (count == 0) {
            cout << "No records yet.\n";
        return;
    }
    cout << left << setw(5) << "No." << setw(28) << "Title"
         << setw(20) << "Author" << setw(8) << "Total"
         << setw(10) << "Borrowed" << "Available\n";
    cout << "-----------------------------------------------------------------------\n";
    for (int i = 0; i < count; i++) {
        int available = stock[i][0] - stock[i][1];
            cout << left << setw(5) << i + 1 << setw(28) << title[i]
                << setw(20) << author[i] << setw(8) << stock[i][0]
                << setw(10) << stock[i][1] << available << "\n";
    }
}

    void searchBook() {
        string key;
    bool found = false;
        cout << "Enter title keyword to search: ";
        getline(cin, key);
    for (int i = 0; i < count; i++) {
        if (title[i].find(key) != string::npos) {
            cout << "Found -> No. " << i + 1 << " | " << title[i]
                 << " by " << author[i]
                 << " | Available: " << stock[i][0] - stock[i][1] << "\n";
            found = true;
        }
    }
    if (!found)
        cout << "Book not found.\n";
}

    void updateBook() {
        int no, choice;
        viewBooks();
        if (count == 0) return;
            cout << "Enter book number to update: ";
            cin >> no;
        if (no < 1 || no > count) {
            cin.ignore();
            cout << "Invalid book number.\n";
        return;
    }
    no--;
    cout << "1. Borrow a copy\n2. Return a copy\n3. Change total copies\n";
    cout << "Choice: ";
    cin >> choice;
    cin.ignore();

    if (choice == 1) {
        if (stock[no][1] < stock[no][0]) {
            stock[no][1]++;
            cout << "Book borrowed. Return within 7 days.\n";
        } else {
            cout << "No copies available.\n";
        }
    } else if (choice == 2) {
        if (stock[no][1] > 0) {
            int days;
                cout << "How many days was it borrowed? ";
                cin >> days;
                cin.ignore();
                stock[no][1]--;
            if (days > 7)
                cout << "Late! Fine = PHP " << (days - 7) * 5 << "\n";
            else
                cout << "Returned on time. No fine.\n";
        } else {
            cout << "No borrowed copies to return.\n";
        }
    } else if (choice == 3) {
        int newTotal;
            cout << "New total copies: ";
            cin >> newTotal;
            cin.ignore();
        if (newTotal >= stock[no][1])
            stock[no][0] = newTotal;
        else
            cout << "Total cannot be less than borrowed copies.\n";
    } else {
        cout << "Invalid choice.\n";
    }
}

    void deleteBook() {
    int no;
    viewBooks();
    if (count == 0) return;
        cout << "Enter book number to delete: ";
        cin >> no;
        cin.ignore();
    if (no < 1 || no > count) {
        cout << "Invalid book number.\n";
        return;
    }
    no--;
    for (int i = no; i < count - 1; i++) {
        title[i]    = title[i + 1];
        author[i]   = author[i + 1];
        stock[i][0] = stock[i + 1][0];
        stock[i][1] = stock[i + 1][1];
    }
    count--;
    cout << "Book deleted.\n";
}

    void displaySummary() {
        int totalCopies = 0, totalBorrowed = 0, most = 0;
        if (count == 0) {
            cout << "No records yet.\n";
        return;
    }
    for (int i = 0; i < count; i++) {
        totalCopies   += stock[i][0];
        totalBorrowed += stock[i][1];
        if (stock[i][1] > stock[most][1])
            most = i;
    }
    cout << "Total book titles : " << count << "\n";
    cout << "Total copies      : " << totalCopies << "\n";
    cout << "Copies borrowed   : " << totalBorrowed << "\n";
    cout << "Copies available  : " << totalCopies - totalBorrowed << "\n";
    cout << fixed << setprecision(1)
         << "Percent borrowed  : " << totalBorrowed * 100.0 / totalCopies << "%\n";
    if (totalBorrowed > 0)
        cout << "Most borrowed     : " << title[most] << "\n";
}

    int main() {
        int choice;

        do {
            cout << "     LIBRARY MANAGEMENT\n";
            cout << "\n================================\n";
            cout << "================================\n";
            cout << "1. Add Book\n";
            cout << "2. View Books\n";
            cout << "3. Search Book\n";
            cout << "4. Update Book\n";
            cout << "5. Delete Book\n";
            cout << "6. Display Summary\n";
            cout << "7. Exit\n";
            cout << "================================\n";
            cout << "Enter your choice: ";
            cin >> choice;
            cin.ignore();

        switch (choice) {
            case 1: addBook();        break;
            case 2: viewBooks();      break;
            case 3: searchBook();     break;
            case 4: updateBook();     break;
            case 5: deleteBook();     break;
            case 6: displaySummary(); break;
            case 7: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 7);

    return 0;
}

