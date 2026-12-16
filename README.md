🔐 Password Security and User Authentication System

1. Project Overview

The Password Security and User Authentication System is a C programming mini-project designed to provide secure user registration and login authentication.

The system evaluates password strength, verifies user credentials, monitors unsuccessful login attempts, locks accounts after repeated failures, and maintains login activity reports.

2. Problem Statement

Develop a user authentication application to register users, validate login credentials, evaluate password strength, monitor unsuccessful login attempts, lock accounts after repeated failures and maintain login activity reports.

3. Objectives

- Provide secure user registration.
- Validate login credentials.
- Evaluate password strength.
- Prevent unauthorized access.
- Lock accounts after three consecutive incorrect password attempts.
- Maintain login activity records.
- Store user information using file handling.

4. Features

1. User Registration: Allows new users to create an account.
2. Password Strength Checker: Evaluates passwords based on length, uppercase letters, lowercase letters, numbers and special characters.
3. Secure Password Storage: Uses salted PBKDF2-HMAC-SHA256 hashing instead of storing plain-text passwords.
4. Login Authentication: Verifies usernames and passwords.
5. Account Locking: Locks an account after three consecutive incorrect password attempts.
6. Login Activity Report: Records successful and unsuccessful login activities.
7. File Storage: Saves user records and login history permanently.

5. Technologies Used

- Programming Language: C
- Compiler: GCC
- Cryptographic Library: OpenSSL
- Version Control: Git and GitHub
- File Handling: C File I/O

6. Project Structure

Password-Security-System/
│
├── main.c
├── auth.c
├── password.c
├── storage.c
├── auth.h
├── README.md
│
├── users.dat
└── login_activity.txt

Module Description

File| Description
main.c| Main menu and program execution
auth.c| User registration, login validation and account locking
password.c| Password strength checking and hashing
storage.c| File operations and activity reports
auth.h| Structures, unions and function declarations

7. Division of Work

Team Member| Module| Responsibility
Member 1| main.c| Main menu and program control
Member 2| auth.c| Registration and authentication
Member 3| password.c| Password strength and hashing
Member 4| storage.c| File handling and reports

All four modules are integrated into one working C application.

8. C Programming Concepts Implemented

1. Arrays

- Store usernames, passwords and user records.

2. Functions

- "registerUser()"
- "validateLogin()"
- "checkPasswordStrength()"
- "lockAccount()"
- "generateReport()"

3. Pointers

- Pass user records and login activity data to functions.

4. Structures

- "User"
- "LoginAttempt"
- "AccountStatus"
- "SecurityConfig"

5. Union

- "AuthMethodData" stores alternative authentication information.

6. File Pointers

- "FILE *" is used to read and write user records and login reports.

7. Storage Classes

- "static" – Maintains the failed login counter within the authentication module.
- "register" – Used for the password-processing loop counter.
- "auto" – Used for temporary password-length calculation.
- "extern" – Shares security configuration between source files.

9. Algorithm

1. Start the application.
2. Display the main menu.
3. Select registration or login.
4. During registration:
   - Enter username.
   - Check username availability.
   - Enter and confirm password.
   - Evaluate password strength.
   - Generate a random salt.
   - Generate and save the password hash.
5. During login:
   - Enter username and password.
   - Verify the entered credentials.
   - If correct, allow access.
   - If incorrect, increase the failed attempt count.
   - Lock the account after three consecutive failures.
6. Generate the login activity report when requested.
7. Exit the application.

10. How to Compile and Run

Prerequisites

Install:

- GCC compiler
- OpenSSL development library

Compilation

Compile all four C source files together:

gcc main.c auth.c password.c storage.c -o password_system -lcrypto

Execution

On Linux:

./password_system

On Windows:

password_system.exe

OpenSSL headers and libraries must be correctly configured for Windows compilation.

11. Expected Output

The application displays the following menu:

========================================
 PASSWORD SECURITY AND AUTHENTICATION
========================================

1. Register new user
2. Login
3. View login activity report
4. Exit

Enter your choice:

Testing Scenarios

Test Case| Expected Result
New user registration| Registration successful
Weak password| Stronger password requested
Correct login credentials| Login successful
Incorrect password| Failed attempt count increases
Three incorrect attempts| Account locked
View activity report| Login records displayed


12. Future Enhancements

- OTP-based two-factor authentication.
- Secure password recovery.
- Administrator account management.
- Automatic account unlocking after a specified period.
- Graphical user interface.
- Improved database integration.

13. Conclusion

The Password Security and User Authentication System demonstrates the implementation of secure authentication techniques using C programming.

The project integrates arrays, functions, pointers, structures, unions, file handling and storage classes into a practical application. It also introduces password hashing, failed login monitoring and account locking to improve authentication security.
Team Name: 404 not found
Course: C Programming

Project Number: 17
