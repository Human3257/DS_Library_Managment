#include <iostream>
#include <limits>
#include "BookList.h"
#include "FileHandler.h"
#include "User.h"

using namespace std;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void displayAdminMenu() {
    cout << "\n╔════════════════════════════════════════╗\n";
    cout << "║ ADMIN MENU ║\n";
    cout << "╚════════════════════════════════════════╝\n";
    cout << " 1. Delete Book\n";
    cout << " 2. Search Book\n";
    cout << " 3. Display All Books\n";
    cout << " 4. Add New User\n";
    cout << " 5. Delete a User\n";
    cout << " 6. View Users by Role\n";
    cout << " 7. Save and Logout\n";
    cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
    cout << "Enter your choice: ";
}

void displayLibrarianMenu() {
    cout << "\n╔════════════════════════════════════════╗\n";
    cout << "║       LIBRARIAN MENU                  ║\n";
    cout << "╚════════════════════════════════════════╝\n";
    cout << "  1. Add New Book\n";
    cout << "  2. Add copies to an existing book\n";
    cout << "  3. Search Book\n";
    cout << "  4. Display All Books\n";
    cout << "  5. Save and Logout\n";
    cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
    cout << "Enter your choice: ";
}

void displayStudentMenu() {
    cout << "\n╔════════════════════════════════════════╗\n";
    cout << "║         STUDENT MENU                  ║\n";
    cout << "╚════════════════════════════════════════╝\n";
    cout << "  1. Search Book\n";
    cout << "  2. Request Book\n";
    cout << "  3. Display All Books\n";
    cout << "  4. Logout\n";
    cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
    cout << "Enter your choice: ";
}

void handleAdminMenu(BookList& library, UserManager& userManager, FileHandler& fileHandler) {
    int choice;
    
    while (true) {
        displayAdminMenu();
        cin >> choice;
        
        if (cin.fail()) {
            clearInput();
            cout << "\n❌ Invalid input!\n";
            continue;
        }
        clearInput();
        
        switch (choice) {     
            case 1: { // Delete Book
                string id;
                cout << "\n── Delete Book ──\n";
                cout << "Enter Book ID: ";
                cin >> id;
                clearInput();
                
                if (library.deleteBookNode(id)) {
                    cout << "\n✓ Book deleted successfully!\n";
                } else {
                    cout << "\n❌ Book not found!\n";
                }
                break;
            }
            
            case 2: { // Search Book
                int searchChoice;
                cout << "\n── Search Book ──\n";
                cout << "1. By ID  2. By Title  3. By Author\n";
                cout << "Enter choice: ";
                cin >> searchChoice;
                clearInput();
                
                if (searchChoice == 1) {
                    string id;
                    cout << "Enter Book ID: ";
                    cin >> id;
                    clearInput();
                    
                    BookNode* bookNode = library.searchByID(id);
                    if (bookNode != nullptr) {
                        library.displayBook(bookNode);
                    } else {
                        cout << "\n❌ Book not found!\n";
                    }
                } else if (searchChoice == 2) {
                    string title;
                    cout << "Enter Title: ";
                    getline(cin, title);
                    library.searchByTitle(title);
                } else if (searchChoice == 3) {
                    string author;
                    cout << "Enter Author: ";
                    getline(cin, author);
                    library.searchByAuthor(author);
                }
                break;
            }
            
            case 3: // Display All
                library.displayAll();
                break;
            
            case 4:
                userManager.addUserInteractive();
                break;

            case 5:
                userManager.deleteUserInteractive();
                break;

            case 6:
                userManager.displayUsersByRole();
                break;
            
            case 7: // Logout
                fileHandler.saveToFile(library);
                userManager.saveUsersToFile();
                userManager.logout();
                return;
                
            default:
                cout << "\n❌ Invalid choice!\n";
        }
    }
}

void handleLibrarianMenu(BookList& library, UserManager& userManager, FileHandler& fileHandler) {
    int choice;
    
    while (true) {
        displayLibrarianMenu();
        cin >> choice;
        
        if (cin.fail()) {
            clearInput();
            cout << "\n❌ Invalid input!\n";
            continue;
        }
        clearInput();
        
        switch (choice) {
            case 1: { // Add Book
                 int copies;
                string title, id, author;
                
                cout << "\n── Add New Book ──\n";
                cout << "Enter Book ID: ";
                cin >> id;
                clearInput();
                
                cout << "Enter Title: ";
                getline(cin, title);
                
                cout << "Enter Author: ";
                getline(cin, author);
                
                cout << "Enter Total Copies: ";
                cin >> copies;
                clearInput();
                
                library.insertBook(id, title, author, copies);
                break;
            }

            case 2: {
                int copiesToAdd;
                string bookID;

                cout << "\n── Add Copies ──\n";
                cout << "Enter Book ID: ";
                getline(cin, bookID);

                cout << "Enter number of copies to add: ";
                cin >> copiesToAdd;
                clearInput();

                library.addCopy(bookID, copiesToAdd);
                break;
            }
            
            case 3: { // Search
                int searchChoice;
                cout << "\n── Search Book ──\n";
                cout << "1. By ID  2. By Title  3. By Author\n";
                cout << "Enter choice: ";
                cin >> searchChoice;
                clearInput();
                
                if (searchChoice == 1) {
                    string id;
                    cout << "Enter Book ID: ";
                    cin >> id;
                    clearInput();
                    
                    BookNode* bookNode = library.searchByID(id);
                    if (bookNode != nullptr) {
                        library.displayBook(bookNode);
                    } else {
                        cout << "\n❌ Book not found!\n";
                    }
                } else if (searchChoice == 2) {
                    string title;
                    cout << "Enter Title: ";
                    getline(cin, title);
                    library.searchByTitle(title);
                } else if (searchChoice == 3) {
                    string author;
                    cout << "Enter Author: ";
                    getline(cin, author);
                    library.searchByAuthor(author);
                }
                break;
            }
            
            case 4: // Display All
                library.displayAll();
                break;
            
            case 5: // Logout
                fileHandler.saveToFile(library);
                userManager.saveUsersToFile();
                userManager.logout();
                return;
            
            default:
                cout << "\n❌ Invalid choice!\n";
        }
    }
}

void handleStudentMenu(BookList& library, UserManager& userManager, FileHandler& fileHandler) {
    int choice;
    string studentID = userManager.getCurrentUser()->userID;
    
    while (true) {
        displayStudentMenu();
        cin >> choice;
        
        if (cin.fail()) {
            clearInput();
            cout << "\n❌ Invalid input!\n";
            continue;
        }
        clearInput();
        
        switch (choice) {
            case 1: { // Search
                int searchChoice;
                cout << "\n── Search Book ──\n";
                cout << "1. By ID  2. By Title  3. By Author\n";
                cout << "Enter choice: ";
                cin >> searchChoice;
                clearInput();
                
                if (searchChoice == 1) {
                    string id;
                    cout << "Enter Book ID: ";
                    cin >> id;
                    clearInput();
                    
                    BookNode* bookNode = library.searchByID(id);
                    if (bookNode != nullptr) {
                        library.displayBook(bookNode);
                    } else {
                        cout << "\n❌ Book not found!\n";
                    }
                } else if (searchChoice == 2) {
                    string title;
                    cout << "Enter Title: ";
                    getline(cin, title);
                    library.searchByTitle(title);
                } else if (searchChoice == 3) {
                    string author;
                    cout << "Enter Author: ";
                    getline(cin, author);
                    library.searchByAuthor(author);
                }
                break;
            }
            
            case 2: { // Request Book
                string bookID;
                cout << "\n── Request Book ──\n";
                cout << "Enter Book ID: ";
                cin >> bookID;
                clearInput();
                
                library.issueBook(bookID, studentID);
                break;
            }
            
            case 3: // Display All
                library.displayAll();
                break;
            
            case 4: // Logout
                fileHandler.saveToFile(library);
                userManager.saveUsersToFile();
                userManager.logout();
                return;
            
            default:
                cout << "\n❌ Invalid choice!\n";
        }
    }
}

int main() {
    BookList library;
    FileHandler fileHandler("library.txt", "queue.txt");
    UserManager userManager("users.dat");
    
    cout << "\n╔════════════════════════════════════════╗\n";
    cout << "║  LIBRARY MANAGEMENT SYSTEM STARTUP    ║\n";
    cout << "╚════════════════════════════════════════╝\n";
    fileHandler.loadFromFile(library);
    
    while (true) {
        cout << "\n╔════════════════════════════════════════╗\n";
        cout << "║           LOGIN SYSTEM                ║\n";
        cout << "╚════════════════════════════════════════╝\n";
        cout << "Default accounts:\n";
        cout << "  Admin:     username: admin,     password: admin123\n";
        cout << "  Librarian: username: librarian, password: lib123\n";
        cout << "  Student:   username: student,   password: stud123\n";
        cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
        
        string username, password;
        cout << "Username: ";
        getline(cin, username);
        cout << "Password: ";
        getline(cin, password);
        
        if (userManager.login(username, password)) {
            User* currentUser = userManager.getCurrentUser();
            cout << "\n✓ Login successful! Welcome, " 
                 << userManager.getRoleName(currentUser->role) << "!\n";
            
            if (currentUser->role == ADMIN) {
                handleAdminMenu(library, userManager, fileHandler);
            } else if (currentUser->role == LIBRARIAN) {
                handleLibrarianMenu(library, userManager, fileHandler);
            } else {
                handleStudentMenu(library, userManager, fileHandler);
            }
        } else {
            cout << "\n❌ Invalid credentials! Try again.\n";
        }
        
        cout << "\nDo you want to exit the system? (y/n): ";
        char exitChoice;
        cin >> exitChoice;
        clearInput();
        
        if (exitChoice == 'y' || exitChoice == 'Y') {
            cout << "\n╔════════════════════════════════════════╗\n";
            cout << "║    Thank you for using LMS!           ║\n";
            cout << "╚════════════════════════════════════════╝\n";
            break;
        }
    }
    
    return 0;
}

