#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include "Book.h"
#include "BookList.h"
#include <fstream>
#include <sstream>
using namespace std;

class FileHandler {
private:
    string bookFilename;
    string queueFilename;

public:
    FileHandler(string bookFile = "library.txt",
                string queueFile = "queue.txt") {
        bookFilename = bookFile;
        queueFilename = queueFile;
    }

    void saveToFile(BookList& bookList) {
        // ===== Save books =====
        ofstream bookFile(bookFilename);
        if (!bookFile.is_open()) {
            cout << "\n❌ Error: Unable to open file for writing!\n";
            return;
        }

        bookFile << "BookID,Title,Author,TotalCopies,AvailableCopies\n";
        BookNode* current = bookList.getHead();

        while (current != nullptr) {
            bookFile << current->bookID << ","
                     << current->title << ","
                     << current->author << ","
                     << current->totalCopies << ","
                     << current->availableCopies << "\n";
            current = current->next;
        }
        bookFile.close();

        // ===== Save waiting queues =====
        ofstream queueFile(queueFilename);
        if (!queueFile.is_open()) {
            cout << "\n❌ Error: Unable to open queue file for writing!\n";
            return;
        }

        queueFile << "BookID,StudentIDs\n";

        BookNode* b = bookList.getHead();
        while (b != nullptr) {
            if (!b->waitingList.isEmpty()) {
                queueFile << b->bookID << ",";
                QueueNode* q = b->waitingList.front;
                while (q != nullptr) {
                    queueFile << q->studentID;
                    if (q->next != nullptr) queueFile << ";";
                    q = q->next;
                }
                queueFile << "\n";
            }
            b = b->next;
        }
        queueFile.close();
    }

    void loadFromFile(BookList& bookList) {
        // ===== Load books =====
        ifstream bookFile(bookFilename);
        if (!bookFile.is_open()) {
            cout << "\nℹ️  No data file found. Starting fresh.\n";
            return;
        }

        string line;
        getline(bookFile, line); // skip header

        while (getline(bookFile, line)) {
            stringstream ss(line);
            string item;

            getline(ss, item, ',');
            string bookID = item;

            getline(ss, item, ',');
            string title = item;

            getline(ss, item, ',');
            string author = item;

            getline(ss, item, ',');
            int totalCopies = stoi(item);

            getline(ss, item, ',');
            int availableCopies = stoi(item);

            bookList.insertBook(bookID, title, author, totalCopies);
            BookNode* bookNode = bookList.searchByID(bookID);
            if (bookNode != nullptr)
                bookNode->availableCopies = availableCopies;
        }
        bookFile.close();

        // ===== Load waiting queues =====
        ifstream queueFile(queueFilename);
        if (!queueFile.is_open()) {
            // No waiting queue file is normal on first run
            return;
        }

        getline(queueFile, line); // skip header

        while (getline(queueFile, line)) {
            stringstream ss(line);
            string bookID, studentsStr;
            getline(ss, bookID, ',');
            getline(ss, studentsStr);

            BookNode* book = bookList.searchByID(bookID);
            if (!book) continue;

            size_t pos = 0;
            while (pos < studentsStr.size()) {
                size_t delimPos = studentsStr.find(';', pos);
                if (delimPos == string::npos) delimPos = studentsStr.size();
                string studentIDStr = studentsStr.substr(pos, delimPos - pos);
                if (!studentIDStr.empty())
                    book->waitingList.enqueue(studentIDStr);
                pos = delimPos + 1;
            }
        }
        queueFile.close();
    }
};

#endif
