#include <iostream>
#include <limits>
#include <windows.h>
#include <sodium.h>
#include "auth.h"

using namespace std;

// Console colour function
void setMainColor(int color) {
    SetConsoleTextAttribute(
        GetStdHandle(STD_OUTPUT_HANDLE), color
    );
}

int main() {

    SetConsoleTitleA("CodeAlpha - Secure Login System");

    if (sodium_init() < 0) {
        setMainColor(12);
        cout << "Security initialization failed!\n";
        setMainColor(7);
        return 1;
    }

    int choice = 0;

    do {
        setMainColor(11);

        cout << "\n==================================================\n";
        cout << "              CODEALPHA INTERNSHIP\n";
        cout << "         LOGIN AND REGISTRATION SYSTEM\n";
        cout << "==================================================\n";

        setMainColor(10);
        cout << "         Secure Authentication Enabled\n";

        setMainColor(11);
        cout << "--------------------------------------------------\n";

        setMainColor(15);
        cout << "\n   [1] Register New Account\n";
        cout << "   [2] Login to Account\n";
        cout << "   [3] Exit Application\n";

        setMainColor(11);
        cout << "\n--------------------------------------------------\n";

        setMainColor(14);
        cout << "Enter your choice: ";

        setMainColor(7);

        if (!(cin >> choice)) {

            if (cin.eof()) return 0;

            cin.clear();
            cin.ignore(
                numeric_limits<streamsize>::max(), '\n'
            );

            setMainColor(12);
            cout << "Invalid input!\n";
            setMainColor(7);

            continue;
        }

        switch (choice) {

            case 1:
                registerUser();
                break;

            case 2:
                loginUser();
                break;

            case 3:
                setMainColor(10);

                cout << "\n==================================================\n";
                cout << "          Thank you for visiting!\n";
                cout << "            Have a great day!\n";
                cout << "==================================================\n";

                setMainColor(7);
                break;

            default:
                setMainColor(12);
                cout << "Invalid choice! Please try again.\n";
                setMainColor(7);
        }

    } while (choice != 3);

    setMainColor(7);

    return 0;
}