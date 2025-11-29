#ifndef BOOK_H
#define BOOK_H

#include <iostream>
#include <string>
using namespace std;

// ================== LINKED QUEUE (waiting list) ==================
struct QueueNode {
    string studentID;
    QueueNode* next;
};

struct Queue {
    QueueNode* front;
    QueueNode* rear;

    Queue() {
        front = rear = nullptr;
    }

    bool isEmpty() {
        return front == nullptr;
    }

    bool contains(const string& studentID) {
        QueueNode* temp = front;
        while (temp != nullptr) {
            if (temp->studentID == studentID)
                return true;
            temp = temp->next;
        }
        return false;
    }

    void enqueue(const string& studentID) {
        if (contains(studentID)) {
            cout << "Student already in waiting list." << endl;
            return;
        }
        QueueNode* temp = new QueueNode{ studentID, nullptr };
        if (rear == nullptr) {
            front = rear = temp;
            return;
        }
        rear->next = temp;
        rear = temp;
    }

    string dequeue() {
        if (isEmpty()) {
            return "";          // ПУСТАЯ строка как признак "никого нет"
        }
        string val = front->studentID;
        QueueNode* temp = front;
        front = front->next;
        if (front == nullptr) {
            rear = nullptr;
        }
        delete temp;
        return val;
    }

    ~Queue() {
        while (!isEmpty()) {
            dequeue();
        }
    }
};

// ================== SINGLY LINKED LIST OF BOOKS ==================

struct BookNode {
    string bookID;
    string title;
    string author;
    int totalCopies;
    int availableCopies;
    Queue waitingList;
    BookNode* next;

    BookNode(const string& id, const string& t,
             const string& a, int total)
        : bookID(id), title(t), author(a),
          totalCopies(total), availableCopies(total),
          next(nullptr) {}
};

struct List {
    BookNode* head;

    List() { head = nullptr; }

    void insertSorted(BookNode* newBook) {
        if (head == nullptr || newBook->bookID < head->bookID) {
            newBook->next = head;
            head = newBook;
            return;
        }
        BookNode* current = head;
        while (current->next != nullptr &&
               current->next->bookID < newBook->bookID) {
            current = current->next;
        }
        newBook->next = current->next;
        current->next = newBook;
    }

    void Display() {
        BookNode* ptr = head;
        while (ptr != nullptr) {
            cout << ptr->bookID << " ";
            ptr = ptr->next;
        }
        cout << "NULL" << endl;
    }

    bool match(BookNode* b,
               const string& id,
               const string& title,
               const string& author) {
        bool idMatches     = (!id.empty()     && b->bookID == id);
        bool titleMatches  = (!title.empty()  && b->title  == title);
        bool authorMatches = (!author.empty() && b->author == author);
        return idMatches || titleMatches || authorMatches;
    }

    bool deleteBook(const string& id,
                    const string& title,
                    const string& author) {
        if (id.empty() && title.empty() && author.empty()) {
            cout << "Please provide at least one search field." << endl;
            return false;
        }
        BookNode* cur  = head;
        BookNode* prev = nullptr;
        while (cur != nullptr && !match(cur, id, title, author)) {
            prev = cur;
            cur  = cur->next;
        }
        if (cur == nullptr) {
            cout << "Book not found." << endl;
            return false;
        }
        if (cur == head) {
            head = head->next;
        } else {
            prev->next = cur->next;
        }
        delete cur;
        return true;
    }

    ~List() {
        BookNode* cur = head;
        while (cur != nullptr) {
            BookNode* nextNode = cur->next;
            delete cur;
            cur = nextNode;
        }
    }
};

#endif // BOOK_H
