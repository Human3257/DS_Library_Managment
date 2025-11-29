#ifndef USER_H

#define USER_H

#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

enum UserRole {
    ADMIN,
    LIBRARIAN,
    STUDENT
};

struct User {
    string userID;
    string username;
    string password;
    UserRole role;
    User* next;

    User(string id, string uname, string pass, UserRole r) {
        userID = id;
        username = uname;
        password = pass;
        role = r;
        next = nullptr;
    }
};

class UserManager {
private:
    User* head;
    User* currentUser;
    string usersFilePath;

    // Find user by username
    User* findUser(string username) {
        User* current = head;
        while (current != nullptr) {
            if (current->username == username) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }

    // Вспомогательный метод для конвертации role в строку
    string roleToString(UserRole role) {
        switch (role) {
            case ADMIN: return "ADMIN";
            case LIBRARIAN: return "LIBRARIAN";
            case STUDENT: return "STUDENT";
            default: return "UNKNOWN";
        }
    }

    // Вспомогательный метод для конвертации строки в role
    UserRole stringToRole(string roleStr) {
        if (roleStr == "ADMIN") return ADMIN;
        if (roleStr == "LIBRARIAN") return LIBRARIAN;
        if (roleStr == "STUDENT") return STUDENT;
        return STUDENT;
    }

public:
    // Добавление пользователя с вводом из консоли
    bool addUserInteractive() {
        string id, roleChoice;
        string username, password;

        cout << "\n── Add New User ──\n";
        cout << "Enter User ID: ";
        cin >> id;
        cin.ignore();

        cout << "Enter Username: ";
        getline(cin, username);

        if (findUser(username) != nullptr) {
            cout << "❌ Username already exists. Cannot add user.\n";
            return false;
        }

        cout << "Enter Password: ";
        getline(cin, password);

        cout << "Select Role:\n";
        cout << "1. Admin\n2. Librarian\n3. Student\nChoice: ";
        cin >> roleChoice;
        cin.ignore();

        UserRole role;
        if (roleChoice == "1") role = ADMIN;
        else if (roleChoice == "2") role = LIBRARIAN;
        else if (roleChoice == "3") role = STUDENT;
        else {
            cout << "❌ Invalid role selection.\n";
            return false;
        }

        addUser(id, username, password, role);
        cout << "✓ User added successfully: " << username << "\n";
        saveUsersToFile();
        return true;
    }

    // Удаление пользователя по username
    bool deleteUserInteractive() {
        string username;
        cout << "\n── Delete User ──\n";
        cout << "Enter Username to delete: ";
        getline(cin, username);

        User* current = head;
        User* prev = nullptr;

        while (current != nullptr) {
            if (current->username == username) {
                if (prev == nullptr) head = current->next;
                else prev->next = current->next;
                delete current;
                cout << "✓ User '" << username << "' deleted successfully.\n";
                saveUsersToFile();
                return true;
            }

            prev = current;
            current = current->next;
        }

        cout << "❌ User not found: " << username << "\n";
        return false;
    }

    // ========= НОВОЕ: Вывод юзеров по роли =========
    void displayUsersByRole() {
        cout << "\n╔════════════════════════════════════════╗\n";
        cout << "║ VIEW USERS BY ROLE ║\n";
        cout << "╚════════════════════════════════════════╝\n";
        cout << "1. View Librarians\n";
        cout << "2. View Students\n";
        cout << "Enter choice: ";
        
        int choice;
        cin >> choice;
        cin.ignore();

        UserRole roleToDisplay;
        string roleName;

        if (choice == 1) {
            roleToDisplay = LIBRARIAN;
            roleName = "Librarians";
        } else if (choice == 2) {
            roleToDisplay = STUDENT;
            roleName = "Students";
        } else {
            cout << "❌ Invalid choice!\n";
            return;
        }

        cout << "\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
        cout << "         " << roleName << " List\n";
        cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";

        User* current = head;
        bool found = false;
        int count = 1;

        while (current != nullptr) {
            if (current->role == roleToDisplay) {
                cout << count << ". ID: " << current->userID
                     << " | Username: " << current->username
                     << " | Password: " << current->password << "\n";
                found = true;
                count++;
            }
            current = current->next;
        }

        if (!found) {
            cout << "❌ No " << roleName << " found.\n";
        }
        cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
    }

    // Вывод всех пользователей
    void displayAllUsers() {
        cout << "\n── Current Users ──\n";
        User* current = head;
        while (current != nullptr) {
            cout << "ID: " << current->userID
                 << ", Username: " << current->username
                 << ", Role: " << getRoleName(current->role) << "\n";
            current = current->next;
        }
        cout << "────────────────────\n";
    }

    // Сохранение юзеров в файл
    void saveUsersToFile() {
        ofstream file(usersFilePath);
        if (!file) {
            cout << "❌ Warning: Cannot open " << usersFilePath << " for writing.\n";
            return;
        }

        User* current = head;
        while (current != nullptr) {
            file << current->userID << "|"
                 << current->username << "|"
                 << current->password << "|"
                 << roleToString(current->role) << "\n";
            current = current->next;
        }
        file.close();
    }

    // Загрузка юзеров из файла
    void loadUsersFromFile() {
        ifstream file(usersFilePath);
        if (!file) {
            cout << "⚠️  No existing users file found. Creating new one.\n";
            return;
        }

        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;

            stringstream ss(line);
            string id, username, password, roleStr;

            getline(ss, id, '|');
            getline(ss, username, '|');
            getline(ss, password, '|');
            getline(ss, roleStr, '|');

            UserRole role = stringToRole(roleStr);
            addUser(id, username, password, role);
        }
        file.close();
    }

    UserManager(string filePath = "users.dat") : usersFilePath(filePath) {
        head = nullptr;
        currentUser = nullptr;

        loadUsersFromFile();

        if (head == nullptr) {
            cout << "✓ Creating default users...\n";
            addUser("1", "admin", "admin123", ADMIN);
            addUser("2", "librarian", "lib123", LIBRARIAN);
            addUser("3", "student", "stud123", STUDENT);
            saveUsersToFile();
        }
    }

    ~UserManager() {
        saveUsersToFile();

        User* current = head;
        while (current != nullptr) {
            User* temp = current;
            current = current->next;
            delete temp;
        }
    }

    bool addUser(string id, string username, string password, UserRole role) {
        if (findUser(username) != nullptr) {
            return false;
        }

        User* newUser = new User(id, username, password, role);
        newUser->next = head;
        head = newUser;
        return true;
    }

    bool login(string username, string password) {
        User* user = findUser(username);
        if (user != nullptr && user->password == password) {
            currentUser = user;
            return true;
        }
        return false;
    }

    void logout() {
        currentUser = nullptr;
    }

    User* getCurrentUser() {
        return currentUser;
    }

    bool isLoggedIn() {
        return currentUser != nullptr;
    }

    string getRoleName(UserRole role) {
        switch (role) {
            case ADMIN: return "Admin";
            case LIBRARIAN: return "Librarian";
            case STUDENT: return "Student";
            default: return "Unknown";
        }
    }
};

#endif
