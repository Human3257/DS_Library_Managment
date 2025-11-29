#ifndef BOOKLIST_H
#define BOOKLIST_H

#include "Book.h"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

class BookList {
private:
    BookNode* head;   // начало списка книг

public:
    BookList() {
        head = nullptr;
    }

    ~BookList() {
        BookNode* current = head;
        while (current != nullptr) {
            BookNode* temp = current;
            current = current->next;
            delete temp;
        }
    }

    // ========= INSERT =========
    bool insertBook(string id, string title, string author, int totalCopies) {
        if (searchByID(id) != nullptr) {
            cout << "\n❌ Error: Book ID " << id << " already exists!\n";
            return false;
        }

        // конструктор BookNode нужно сделать в Book.h
        BookNode* newBookNode = new BookNode(id, title, author, totalCopies);

        if (head == nullptr || head->bookID > id) {
            newBookNode->next = head;
            head = newBookNode;
        } else {
            BookNode* current = head;
            while (current->next != nullptr && current->next->bookID < id) {
                current = current->next;
            }
            newBookNode->next = current->next;
            current->next = newBookNode;
        }
        
        return true;
    }

    // ========= DELETE =========
    bool deleteBookNode(string bookID) {
        if (head == nullptr) return false;

        BookNode* current = head;
        BookNode* prev = nullptr;

        while (current != nullptr && current->bookID != bookID) {
            prev = current;
            current = current->next;
        }

        if (current == nullptr) return false;

        if (prev == nullptr) head = current->next;
        else prev->next = current->next;

        delete current;
        return true;
    }


    // ========= SEARCH =========
// ========= SEARCH =========
  // Хелпер для приведения строки к нижнему регистру

  bool stringContains(const string& text, const string& query) {
    string t = toLower(text);
    string q = toLower(query);

    // если пустой
    if (q.empty()) return true;

    // Если запрос длиннее текста, смысла искать нет
    if (q.size() > t.size()) return false;

    // Внешний цикл: выбираем позицию в тексте, с которой пробуем совпасть
    for (size_t i = 0; i <= t.size() - q.size(); ++i) {
        bool ok = true;

        // Внутренний цикл: посимвольно сравниваем query с text, начиная с позиции i
        for (size_t j = 0; j < q.size(); ++j) {
            if (t[i + j] != q[j]) {
                ok = false;      // не совпало
                break;           // выходим из внутреннего цикла
            }
        }

        if (ok) {
            // Нашли полное совпадение подстроки начиная с позиции i
            return true;
        }
    }
    // Нигде не совпало
    return false;
}

string toLower(const string& s) {
    string res = s;
    for (size_t i = 0; i < res.size(); ++i) {
        unsigned char c = res[i];
        res[i] = std::tolower(c);
    }
    return res;
}

// Поиск по ID (можно оставить чувствительным к регистру, если ID только цифры)
BookNode* searchByID(const string& id) {
    BookNode* current = head;
    string query = toLower(id);

    while (current != nullptr) {
        if (toLower(current->bookID) == query) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void searchByTitle(const string& title) {
    BookNode* current = head;
    bool found = false;

    while (current != nullptr) {
        // Частичное совпадение по названию, без учета регистра
        if (stringContains(current->title, title)) {
            displayBook(current);
            found = true;
        }
        current = current->next;
    }

    if (!found) {
        cout << "\n❌ No books found with title containing: " << title << "\n";
    }
}

// Поиск по автору (без учёта регистра, частичное совпадение)
void searchByAuthor(const string& author) {
    BookNode* current = head;
    bool found = false;

    while (current != nullptr) {
        // Частичное совпадение по автору, без учета регистра
        if (stringContains(current->author, author)) {
            displayBook(current);
            found = true;
        }
        current = current->next;
    }

    if (!found) {
        cout << "\n❌ No books found by author: " << author << "\n";
    }
}

    // ========= ISSUE =========
    void issueBook(string bookID, string studentID) {
        BookNode* bookNode = searchByID(bookID);
        if (bookNode == nullptr) {
            cout << "\n❌ Book not found!\n";
            return;
        }

        cout << "\nBook with ID " << bookID << ":\n";
        cout << "ID: " << bookNode->bookID << "\n";
        cout << "Title: " << bookNode->title << "\n";
        cout << "Author: " << bookNode->author << "\n";
        cout << "Total Copies: " << bookNode->totalCopies << "\n";
        cout << "Available Copies: " << bookNode->availableCopies << "\n";

        if (bookNode->availableCopies > 0) {
            bookNode->availableCopies--;
            cout << "\n✓ Book issued successfully to Student ID: " << studentID << "\n";
            cout << "Available copies now: " << bookNode->availableCopies << "\n";
        } else {
            char choice;
            cout << "\nUnfortunately there are no available copies, do you want to join the queue? (y/n): ";
            cin >> choice;
            cin.ignore();

            if (choice == 'y' || choice == 'Y') {
                if (bookNode->waitingList.contains(studentID)) {
                    cout << "❌ You are already in the waiting queue for this book.\n";
                } else {
                    bookNode->waitingList.enqueue(studentID);
                    cout << "⏳ You have been added to the waiting queue.\n";
                }
            } else if (choice == 'n' || choice == 'N') {
                cout << "You chose not to join the queue.\n";
            } else {
                cout << "Invalid choice. Please try issuing the book again.\n";
            }
        }
    }

    // ========= RETURN =========
    void returnBook(string bookID, string studentID) {
        BookNode* bookNode = searchByID(bookID);
        if (bookNode == nullptr) {
            cout << "\n❌ Book not found!\n";
            return;
        }

        if (!bookNode->waitingList.isEmpty()) {
            string nextStudent = bookNode->waitingList.dequeue();
            cout << "\n✓ Book returned by Student " << studentID << "\n";
            cout << "✓ Book immediately issued to Student " << nextStudent << " from waiting queue.\n";
        } else {
            bookNode->availableCopies++;
            cout << "\n✓ Book returned successfully by Student " << studentID << "\n";
            cout << "Available copies now: " << bookNode->availableCopies << "\n";
        }
    }

    // ========= ADD COPIES =========
    void addCopy(string bookID, int copiesToAdd) {
        BookNode* bookNode = searchByID(bookID);

        if (bookNode == nullptr) {
            cout << "\n❌ Book not found with ID: " << bookID << "\n";
            return;
        }

        if (copiesToAdd <= 0) {
            cout << "\n❌ Invalid number of copies to add!\n";
            return;
        }

        bookNode->totalCopies     += copiesToAdd;
        bookNode->availableCopies += copiesToAdd;

        cout << "\n✓ Added " << copiesToAdd << " copies to book ID " << bookID << "\n";
        cout << "Total Copies: "     << bookNode->totalCopies     << "\n";
        cout << "Available Copies: " << bookNode->availableCopies << "\n";
    }

    // ========= UNAVAILABLE BOOKS =========
    void showUnavailableBooks() {
        BookNode* cur = head;

        cout << "\nBooks with 0 available copies:\n";
        cout << "---------------------------------\n";

        bool found = false;
        while (cur != nullptr) {
            if (cur->availableCopies == 0) {
                cout << cur->bookID << " - " << cur->title << endl;
                found = true;
            }
            cur = cur->next;
        }

        if (!found)
            cout << "All books are available.\n";
    }

    // ========= EDIT IN FILE (оставлена как есть, но ID сейчас string) =========
    void editBook() {
        string searchID;
        cout << "Enter the ID of the book you want to edit: ";
        cin >> searchID;

        ifstream fin("Library.txt");
        if (!fin) {
            cout << "Error: Cannot open Library.txt\n";
            return;
        }

        ofstream temp("Temp.txt");
        if (!temp) {
            cout << "Error: Cannot open Temp.txt\n";
            return;
        }

        string line;
        bool found = false;

        while (getline(fin, line)) {
            stringstream ss(line);
            string id, title, author;
            int total, available;

            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, author, ',');
            ss >> total;
            ss.ignore();
            ss >> available;

            if (id == searchID) {
                found = true;

                cout << "\nCurrent Information:\n";
                cout << "ID: " << id << "\n";
                cout << "Title: " << title << "\n";
                cout << "Author: " << author << "\n\n";

                cout << "Enter new ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter new Title: ";
                getline(cin, title);
                cout << "Enter new Author: ";
                getline(cin, author);
                cout << "\nBook updated successfully!\n";
            }

            temp << id << "," << title << "," << author << ","
                 << total << "," << available << "\n";
        }

        fin.close();
        temp.close();

        if (!found) {
            cout << "Book with ID " << searchID << " not found.\n";
            remove("Temp.txt");
            return;
        }

        remove("Library.txt");
        rename("Temp.txt", "Library.txt");
    }

    // ========= DISPLAY =========
    void displayBook(BookNode* bookNode) {
        cout << "\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
        cout << "Book ID: " << bookNode->bookID << "\n";
        cout << "Title: " << bookNode->title << "\n";
        cout << "Author: " << bookNode->author << "\n";
        cout << "Total Copies: " << bookNode->totalCopies << "\n";
        cout << "Available Copies: " << bookNode->availableCopies << "\n";

        // считаем длину очереди
        int queueLen = 0;
        QueueNode* q = bookNode->waitingList.front;
        while (q != nullptr) {
            queueLen++;
            q = q->next;
        }
        if (queueLen > 0)
            cout << "⏳ Waiting Queue: " << queueLen << " students waiting\n";

        cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
    }

    void displayAll() {
        if (head == nullptr) {
            cout << "\n❌ No books in the library!\n";
            return;
        }

        cout << "\n═══════════════════════════════════════\n";
        cout << "         ALL BOOKS IN LIBRARY          \n";
        cout << "═══════════════════════════════════════\n";

        BookNode* current = head;
        while (current != nullptr) {
            displayBook(current);
            current = current->next;
        }
    }

    BookNode* getHead() {
        return head;
    }
};

#endif
