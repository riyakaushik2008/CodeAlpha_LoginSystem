
#include <unordered_map>
#include <chrono>
#include <cstdio>
#include <vector>
#include <utility>
#include <windows.h>
#include <conio.h>
#include <cctype>
#include <iostream>
#include <fstream>
#include <string>
#include <sodium.h>
#include "auth.h"

using namespace std;

// ================= COLOUR SYSTEM =================

const int NORMAL = 7;
const int GREEN = 10;
const int CYAN = 11;
const int RED = 12;
const int YELLOW = 14;
const int WHITE = 15;

void setColor(int color) {
    cout.flush();
    SetConsoleTextAttribute(
        GetStdHandle(STD_OUTPUT_HANDLE), color
    );
}

void printMessage(const string& message, int color) {
    setColor(color);
    cout << message;
    setColor(NORMAL);
}

void printHeading(const string& title) {
    setColor(CYAN);

    cout << "\n========================================\n";
    cout << "   " << title << "\n";
    cout << "========================================\n";

    setColor(NORMAL);
}

// ================= LOGIN ATTEMPTS =================

struct LoginAttempt {
    int failedAttempts = 0;
    chrono::steady_clock::time_point lockUntil{};
};

unordered_map<string, LoginAttempt> loginAttempts;

const int MAX_ATTEMPTS = 3;
const int LOCK_SECONDS = 30;

// ================= PASSWORD STRENGTH =================

bool isStrongPassword(const string& password) {

    bool upper = false;
    bool lower = false;
    bool digit = false;
    bool special = false;

    if (password.length() < 8)
        return false;

    for (unsigned char ch : password) {

        if (isupper(ch))
            upper = true;

        else if (islower(ch))
            lower = true;

        else if (isdigit(ch))
            digit = true;

        else if (ispunct(ch))
            special = true;
    }

    return upper && lower && digit && special;
}

void showPasswordRequirements() {

    printMessage("\n[!] Weak Password!\n", YELLOW);

    cout << "Password must contain:\n";
    cout << "- Minimum 8 characters\n";
    cout << "- One uppercase letter\n";
    cout << "- One lowercase letter\n";
    cout << "- One digit\n";
    cout << "- One special character\n";
}

// ================= PASSWORD MASKING =================

string readPassword() {

    string password;

    while (true) {

        int ch = _getch();

        if (ch == 13) {
            break;
        }

        else if (ch == 8) {

            if (!password.empty()) {
                password.pop_back();
                cout << "\b \b" << flush;
            }
        }

        else if (ch == 0 || ch == 224) {
            _getch();
        }

        else if (ch >= 32 && ch <= 126) {
            password += static_cast<char>(ch);
            cout << "*" << flush;
        }
    }

    cout << endl;

    return password;
}

// ================= USER VERIFICATION =================

bool userExists(const string& username) {

    ifstream file("users.txt");

    string storedUsername, storedHash;

    while (file >> storedUsername >> storedHash) {

        if (storedUsername == username) {
            return true;
        }
    }

    return false;
}

// ================= REGISTRATION =================

void registerUser() {

    string username, password;

    printHeading("USER REGISTRATION");

    printMessage("Enter username: ", YELLOW);

    if (!(cin >> username))
        return;

    if (userExists(username)) {

        printMessage(
            "\n[ERROR] Username already exists!\n",
            RED
        );

        return;
    }

    printMessage("Enter password: ", YELLOW);

    password = readPassword();

    if (!isStrongPassword(password)) {
        showPasswordRequirements();
        return;
    }

    char hashedPassword[crypto_pwhash_STRBYTES];

    if (crypto_pwhash_str_alg(
        hashedPassword,
        password.c_str(),
        password.length(),
        crypto_pwhash_OPSLIMIT_INTERACTIVE,
        crypto_pwhash_MEMLIMIT_INTERACTIVE,
        crypto_pwhash_ALG_ARGON2ID13) != 0) {

        printMessage(
            "[ERROR] Password hashing failed!\n",
            RED
        );

        return;
    }

    ofstream file("users.txt", ios::app);

    if (!file) {

        printMessage(
            "[ERROR] Unable to open database!\n",
            RED
        );

        return;
    }

    file << username << " " << hashedPassword << endl;

    file.close();

    if (!file) {

        printMessage(
            "[ERROR] Unable to save account!\n",
            RED
        );

        return;
    }

    printMessage(
        "\n[SUCCESS] Registration successful!\n",
        GREEN
    );

    cout << "You can now login to your account.\n";
}

// ================= LOGIN =================

void loginUser() {

    string username, password;
    string storedUsername, storedHash;

    printHeading("USER LOGIN");

    printMessage("Enter username: ", YELLOW);

    if (!(cin >> username))
        return;

    LoginAttempt& attempt = loginAttempts[username];

    auto now = chrono::steady_clock::now();

    if (now < attempt.lockUntil) {

        auto remaining =
            chrono::duration_cast<chrono::seconds>(
                attempt.lockUntil - now
            ).count() + 1;

        printMessage(
            "\n[LOCKED] Account temporarily locked!\n",
            RED
        );

        cout << "Try again after "
             << remaining << " seconds.\n";

        return;
    }

    if (attempt.failedAttempts >= MAX_ATTEMPTS) {
        attempt.failedAttempts = 0;
    }

    printMessage("Enter password: ", YELLOW);

    password = readPassword();

    ifstream file("users.txt");

    if (!file) {

        printMessage(
            "[ERROR] No registered accounts available!\n",
            RED
        );

        return;
    }

    bool authenticated = false;

    while (file >> storedUsername >> storedHash) {

        if (storedUsername == username) {

            authenticated = (
                crypto_pwhash_str_verify(
                    storedHash.c_str(),
                    password.c_str(),
                    password.length()
                ) == 0
            );

            break;
        }
    }

    file.close();

    if (authenticated) {

        loginAttempts.erase(username);

        printMessage(
            "\n[SUCCESS] Login successful!\n",
            GREEN
        );

        userDashboard(username);

        return;
    }

    attempt.failedAttempts++;

    int remainingAttempts =
        MAX_ATTEMPTS - attempt.failedAttempts;

    printMessage(
        "\n[ERROR] Invalid username or password!\n",
        RED
    );

    setColor(YELLOW);

    cout << "Remaining attempts: "
         << remainingAttempts << "\n";

    setColor(NORMAL);

    if (attempt.failedAttempts >= MAX_ATTEMPTS) {

        attempt.lockUntil =
            chrono::steady_clock::now() +
            chrono::seconds(LOCK_SECONDS);

        printMessage(
            "\n[LOCKED] Account temporarily locked!\n",
            RED
        );

        cout << "Please try again after 30 seconds.\n";
    }
}

// ================= CHANGE PASSWORD =================

void changePassword(const string& username) {

    string currentPassword;
    string newPassword;
    string confirmPassword;

    string storedUsername, storedHash;

    printHeading("CHANGE PASSWORD");

    printMessage("Enter current password: ", YELLOW);

    currentPassword = readPassword();

    ifstream file("users.txt");

    if (!file) {

        printMessage(
            "[ERROR] Unable to open database!\n",
            RED
        );

        return;
    }

    vector<pair<string, string>> users;

    int userIndex = -1;

    while (file >> storedUsername >> storedHash) {

        if (storedUsername == username) {
            userIndex = static_cast<int>(users.size());
        }

        users.push_back({storedUsername, storedHash});
    }

    file.close();

    if (userIndex == -1) {

        printMessage("[ERROR] User not found!\n", RED);

        return;
    }

    if (crypto_pwhash_str_verify(
        users[userIndex].second.c_str(),
        currentPassword.c_str(),
        currentPassword.length()) != 0) {

        printMessage(
            "[ERROR] Incorrect current password!\n",
            RED
        );

        return;
    }

    printMessage("Enter new password: ", YELLOW);

    newPassword = readPassword();

    if (!isStrongPassword(newPassword)) {
        showPasswordRequirements();
        return;
    }

    if (currentPassword == newPassword) {

        printMessage(
            "[!] New password must be different!\n",
            YELLOW
        );

        return;
    }

    printMessage("Confirm new password: ", YELLOW);

    confirmPassword = readPassword();

    if (newPassword != confirmPassword) {

        printMessage(
            "[ERROR] Passwords do not match!\n",
            RED
        );

        return;
    }

    char newHash[crypto_pwhash_STRBYTES];

    if (crypto_pwhash_str_alg(
        newHash,
        newPassword.c_str(),
        newPassword.length(),
        crypto_pwhash_OPSLIMIT_INTERACTIVE,
        crypto_pwhash_MEMLIMIT_INTERACTIVE,
        crypto_pwhash_ALG_ARGON2ID13) != 0) {

        printMessage(
            "[ERROR] Password hashing failed!\n",
            RED
        );

        return;
    }

    users[userIndex].second = newHash;

    ofstream tempFile("users.tmp");

    if (!tempFile) {

        printMessage(
            "[ERROR] Unable to update database!\n",
            RED
        );

        return;
    }

    for (const auto& user : users) {

        tempFile << user.first << " "
                 << user.second << "\n";
    }

    tempFile.close();

    if (!tempFile) {

        remove("users.tmp");

        printMessage(
            "[ERROR] Unable to save changes!\n",
            RED
        );

        return;
    }

    if (!MoveFileExA(
        "users.tmp",
        "users.txt",
        MOVEFILE_REPLACE_EXISTING |
        MOVEFILE_WRITE_THROUGH)) {

        remove("users.tmp");

        printMessage(
            "[ERROR] Database update failed!\n",
            RED
        );

        return;
    }

    printMessage(
        "\n[SUCCESS] Password changed successfully!\n",
        GREEN
    );
}

// ================= USER DASHBOARD =================

void userDashboard(const string& username) {

    string choice;

    while (true) {

        printHeading("SECURE USER DASHBOARD");

        setColor(WHITE);

        cout << "Welcome, " << username << "!\n";

        setColor(NORMAL);

        cout << "Account Status: ";

        printMessage("Active\n", GREEN);

        printMessage(
            "----------------------------------------\n",
            CYAN
        );

        setColor(WHITE);

        cout << "\n[1] View Profile\n";
        cout << "[2] Security Information\n";
        cout << "[3] Change Password\n";
        cout << "[4] Logout\n";

        setColor(NORMAL);

        printMessage(
            "\n----------------------------------------\n",
            CYAN
        );

        printMessage("Enter your choice: ", YELLOW);

        if (!(cin >> choice))
            return;

        if (choice == "1") {

            printHeading("USER PROFILE");

            cout << "Username: " << username << endl;

            cout << "Account Status: ";

            printMessage("Active\n", GREEN);
        }

        else if (choice == "2") {

            printHeading("SECURITY INFORMATION");

            cout << "Password Hashing: Argon2id\n";

            cout << "Authentication: ";

            printMessage("Enabled\n", GREEN);

            cout << "Password Storage: Hashed\n";
            cout << "Password Masking: Enabled\n";
            cout << "Maximum Login Attempts: 3\n";
            cout << "Account Lock Duration: 30 sec\n";
        }

        else if (choice == "3") {

            changePassword(username);
        }

        else if (choice == "4") {

            printMessage(
                "\n[SUCCESS] Logout successful!\n",
                GREEN
            );

            return;
        }

        else {

            printMessage(
                "[ERROR] Invalid choice!\n",
                RED
            );
        }
    }
}