\# 🔐 Secure Login and Registration System



!\[Language](https://img.shields.io/badge/Language-C++-blue)

!\[Platform](https://img.shields.io/badge/Platform-Windows-blue)

!\[Security](https://img.shields.io/badge/Security-Argon2id-green)

!\[Internship](https://img.shields.io/badge/Internship-CodeAlpha-orange)



\## 📌 Project Overview



A console-based Login and Registration System developed using C++ as part of the CodeAlpha C++ Programming Internship — Task 2.



The application demonstrates user authentication, password hashing, password validation, file handling, account management, and protection against repeated failed login attempts.



\## 🚀 Features



\- User registration and login

\- Duplicate username detection

\- Argon2id password hashing using Libsodium

\- Hidden password input

\- Password strength validation

\- Permanent user data storage

\- Interactive user dashboard

\- User profile management

\- Security information display

\- Change password functionality

\- Maximum three consecutive failed login attempts

\- Temporary account lock for 30 seconds

\- Professional coloured console interface

\- Input validation and error handling

\- Secure logout functionality



\## 🛠️ Technology Stack



| Technology | Purpose |

|---|---|

| C++ | Application development |

| Libsodium | Password hashing and verification |

| Argon2id | Password hashing algorithm |

| MSYS2 UCRT64 | Development environment |

| GCC / MinGW-w64 | C++ compiler |

| Windows Console API | Coloured user interface |

| File Handling | Persistent user data storage |

| VS Code | Code editor |

| Git and GitHub | Version control |



\## 📂 Project Structure



```text

CodeAlpha\_LoginSystem/

│

├── main.cpp       # Main application and menu

├── auth.cpp       # Authentication and security logic

├── auth.h         # Function declarations

├── .gitignore     # Excluded private and compiled files

└── README.md      # Project documentation

```



The application automatically creates `users.txt` during registration. This file contains usernames and password hashes and is excluded from version control.



\## 🔒 Security Features



\### Password Hashing



Passwords are hashed using the Argon2id algorithm through the Libsodium library instead of being stored as plaintext.



\### Password Masking



Password characters are displayed as asterisks during input.



\### Password Validation



New passwords must contain:



\- At least eight characters

\- One uppercase letter

\- One lowercase letter

\- One numerical digit

\- One special character



\### Login Attempt Protection



After three consecutive failed login attempts for a username, the application temporarily restricts further login attempts for 30 seconds.



\### Change Password



Authenticated users can update their passwords after verifying their current password and confirming the new password.



\## ⚙️ Installation and Execution



\### Prerequisites



\- Windows operating system

\- MSYS2 with UCRT64

\- GCC C++ compiler

\- Libsodium library



\### Install Dependencies



Run the following command in the MSYS2 UCRT64 terminal:



```bash

pacman -S mingw-w64-ucrt-x86\_64-gcc mingw-w64-ucrt-x86\_64-libsodium

```



\### Compile



Open PowerShell in the project directory:



```powershell

$env:Path = "C:\\msys64\\ucrt64\\bin;" + $env:Path

g++ main.cpp auth.cpp -o login.exe -lsodium

```



\### Run



```powershell

.\\login.exe

```



\## 🖥️ Application Interface



\### Main Menu



```text

==================================================

&#x20;             CODEALPHA INTERNSHIP

&#x20;        LOGIN AND REGISTRATION SYSTEM

==================================================

&#x20;        Secure Authentication Enabled

\--------------------------------------------------



&#x20;  \[1] Register New Account

&#x20;  \[2] Login to Account

&#x20;  \[3] Exit Application



\--------------------------------------------------

```



\### User Dashboard



```text

========================================

&#x20;        SECURE USER DASHBOARD

========================================

Welcome, User!

Account Status: Active



\[1] View Profile

\[2] Security Information

\[3] Change Password

\[4] Logout

========================================

```



\## 🧪 Testing



| Test Case | Result |

|---|---|

| User registration | Passed |

| Valid login | Passed |

| Incorrect password | Passed |

| Duplicate username | Passed |

| Weak password rejection | Passed |

| Password masking | Passed |

| Password change | Passed |

| Old password rejection | Passed |

| New password verification | Passed |

| Temporary account lock | Passed |

| Cooldown verification | Passed |

| Logout | Passed |



\## 📚 Learning Outcomes



\- C++ programming and modular development

\- Authentication and password verification

\- Secure password hashing

\- File handling

\- Data validation

\- STL containers

\- Time-based account locking

\- Windows console programming

\- Git and GitHub version control



\## ⚠️ Limitations



This application is an educational prototype designed for local execution.



\- Login attempt counters reset when the application restarts.

\- The application uses local file-based storage.

\- Concurrent database access is not supported.

\- Password masking and console colours are Windows-specific.

\- Additional security controls are required for production deployment.



\## 🔮 Future Enhancements



\- SQLite database integration

\- Persistent login attempt tracking

\- Two-factor authentication

\- Graphical user interface

\- Password recovery system

\- Cross-platform compatibility



\## 🎓 Internship Details



\- Organization: CodeAlpha

\- Domain: C++ Programming

\- Task: Task 2 — Login and Registration System

\- Project Status: Development Completed



\## ⭐ Acknowledgement



Developed as part of the CodeAlpha C++ Programming Internship to demonstrate practical C++ development and authentication security concepts.
## 📸 Application Screenshots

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

