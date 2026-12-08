# Secure Login and Registration System

![Language](https://img.shields.io/badge/Language-C%2B%2B-blue)
![Platform](https://img.shields.io/badge/Platform-Windows-blue)
![Security](https://img.shields.io/badge/Security-Argon2id-green)
![Internship](https://img.shields.io/badge/Internship-CodeAlpha-orange)

## Project Overview

A console-based Login and Registration System developed using C++ as part of the CodeAlpha C++ Programming Internship - Task 2.

## Features

- User registration and login
- Duplicate username detection
- Argon2id password hashing
- Password masking
- Password strength validation
- Persistent file-based storage
- Interactive user dashboard
- Change password functionality
- Three-attempt login limit
- Temporary account lock for 30 seconds
- Coloured console interface
- Logout functionality

## Technology Stack

| Technology | Purpose |
|---|---|
| C++ | Application development |
| Libsodium | Password hashing and verification |
| Argon2id | Password hashing algorithm |
| MSYS2 UCRT64 | Development environment |
| GCC | C++ compiler |
| Windows Console API | Coloured interface |
| File Handling | User data storage |
| VS Code | Code editor |
| Git and GitHub | Version control |

## Project Structure

- main.cpp - Main application
- auth.cpp - Authentication and security logic
- auth.h - Function declarations
- screenshots/ - Application screenshots
- README.md - Project documentation
- .gitignore - Excluded files

## Security Features

Passwords are hashed using Argon2id instead of being stored as plaintext.

The application validates password strength, masks password input and temporarily locks accounts after three consecutive failed login attempts.

## Installation and Execution

Install GCC and Libsodium using MSYS2 UCRT64.

    pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-libsodium

Compile using PowerShell from the project directory:

    $env:Path = "C:\msys64\ucrt64\bin;" + $env:Path
    g++ main.cpp auth.cpp -o login.exe -lsodium

Run the application:

    .\login.exe

## Application Screenshots

### 1. Main Menu

![Main Menu](screenshots/01_Main_Menu.png)

### 2. User Registration

![Registration](screenshots/02_Registration.png)

### 3. Password Strength Validation

![Weak Password](screenshots/03_Weak_Password.png)

### 4. Successful Login and Dashboard

![Login](screenshots/04_Successful_Login.png)

### 5. Security Information

![Security](screenshots/06_Security_Information.png)

### 6. Change Password

![Change Password](screenshots/07_Change_Password.png)

### 7. Account Lock Protection

![Account Lock](screenshots/08_Account_Lock.png)

### 8. Final Verification

![Verification](screenshots/09_Final_Verification.png)

## Testing Results

| Test Case | Result |
|---|---|
| User Registration | Passed |
| Duplicate Username Detection | Passed |
| Valid Login | Passed |
| Invalid Password | Passed |
| Weak Password Rejection | Passed |
| Password Masking | Passed |
| Password Change | Passed |
| Temporary Account Lock | Passed |
| Account Unlock | Passed |
| Logout | Passed |

## Learning Outcomes

- Modular C++ programming
- Authentication and password hashing
- File handling
- Input validation
- STL containers
- Time-based account locking
- Git and GitHub version control

## Limitations

- Educational prototype for local execution.
- Login attempt counters reset on application restart.
- Local file-based storage.
- Concurrent database access is not supported.
- Windows-specific console features.
- Additional security controls are required for production use.

## Future Enhancements

- Graphical user interface
- SQLite database integration
- Two-factor authentication
- Persistent login attempt tracking
- Password recovery
- Cross-platform compatibility

## Internship Details

- Organization: CodeAlpha
- Domain: C++ Programming
- Task: 02 - Login and Registration System
- Developer: Riya Kaushik
- Status: Completed