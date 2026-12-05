# 🎓 Student Attendance Management System

### A Windows-Based Academic Management Application Built with C++, Win32 API & SQLite

\<p align="center">
&#x20; \<img src="[https://img.shields.io/badge/Language-C%2B%2B-blue?style=for-the-badge&logo=cplusplus](https://img.shields.io/badge/Language-C%2B%2B-blue?style=for-the-badge\&logo=cplusplus)" />
&#x20; \<img src="[https://img.shields.io/badge/GUI-Win32%20API-0078D6?style=for-the-badge&logo=windows](https://img.shields.io/badge/GUI-Win32%20API-0078D6?style=for-the-badge\&logo=windows)" />
&#x20; \<img src="[https://img.shields.io/badge/Database-SQLite-003B57?style=for-the-badge&logo=sqlite](https://img.shields.io/badge/Database-SQLite-003B57?style=for-the-badge\&logo=sqlite)" />
&#x20; \<img src="[https://img.shields.io/badge/Platform-Windows-0078D6?style=for-the-badge&logo=windows](https://img.shields.io/badge/Platform-Windows-0078D6?style=for-the-badge\&logo=windows)" />
\</p>

\<p align="center">
&#x20; \<strong>One System. Three Roles. Smarter Academic Management.\</strong>
\</p>

---

## 📌 About The Project

The **Student Attendance Management System** is a desktop application developed to simplify academic administration and student record management.

Built using C++ and the Windows API, the system provides a graphical interface with role-based access for administrators, teachers, and students.

It integrates an SQLite database for persistent data storage and implements password hashing to improve account security.

The goal is to bring essential academic management operations together in one organized application.

---

## 🖥️ Application Preview

![alt text](image.png)

![alt text](image-1.png)

![alt text](image-2.png)

![alt text](image-3.png)

![alt text](image-4.png)

![alt text](image-5.png)

![alt text](image-6.png)

![alt text](image-7.png)

### 🔐 Login Interface

\<!-- Replace the screenshot path with your actual image path -->

\<p align="center">
&#x20; \<img src="screenshots/login.png" width="85%" alt="Application Login Screen"/>
\</p>

### 📊 Admin Dashboard

\<p align="center">
&#x20; \<img src="screenshots/admin-dashboard.png" width="95%" alt="Admin Dashboard"/>
\</p>

### 👨‍🏫 Teacher Dashboard

\<p align="center">
&#x20; \<img src="screenshots/teacher-dashboard.png" width="95%" alt="Teacher Dashboard"/>
\</p>

### 🎓 Student Dashboard

\<p align="center">
&#x20; \<img src="screenshots/student-dashboard.png" width="95%" alt="Student Dashboard"/>
\</p>

### 📅 Attendance Management

\<p align="center">
&#x20; \<img src="screenshots/attendance.png" width="95%" alt="Attendance Management"/>
\</p>

---

## ✨ Key Features

### 👨‍💼 Administrator Module

- Manage student accounts and records.
- Manage teacher accounts.
- Create and manage classes.
- Access attendance records.
- Manage academic marks.
- View reports and dashboard information.

### 👨‍🏫 Teacher Module

- Access assigned classes.
- View relevant student information.
- Record student attendance.
- Manage student marks.
- View teacher-specific attendance and marks records.

### 👨‍🎓 Student Module

- Access a personal dashboard.
- View individual attendance records.
- Check academic marks.
- Access personal academic information.

### 🔒 Security & Authentication

- Password hashing using PBKDF2-HMAC-SHA256.
- Randomly generated password salts.
- Password verification during login.
- Legacy plaintext password upgrade after successful authentication.
- Role-based application access.

### 🗄️ Database Management

- SQLite database integration.
- Persistent data storage.
- Organized academic records.
- Database-driven user authentication and management.

---

## 🛠️ Technology Stack

| Technology             | Usage                       |
| :--------------------- | :-------------------------- |
| **C++**                | Core application logic      |
| **Win32 API**          | Windows graphical interface |
| **SQLite**             | Relational database         |
| **Windows BCrypt**     | Password hashing            |
| **MinGW-w64**          | C/C++ compiler              |
| **Visual Studio Code** | Development environment     |

---

## 📂 Project Structure

```text
Student-Attendance-Management-System/
│
├── include/
│   ├── Database.h
│   └── window.h
│
├── src/
│   ├── Database.cpp
│   ├── password.cpp
│   └── window.cpp
│
├── external/
│   └── sqlite/
│       └── sqlite3.c
│
├── data/
│
├── screenshots/
│
├── main.cpp
├── README.md
└── .gitignore
```

---

## ⚙️ Installation & Setup

### Prerequisites

Before running the application, make sure you have:

- Windows OS
- Visual Studio Code
- MinGW-w64 compiler
- SQLite source file included in the project

### 1. Clone the Repository

```bash
git clone YOUR_REPOSITORY_URL
```

### 2. Open the Project

Open the downloaded project folder in Visual Studio Code.

### 3. Compile SQLite

Run this command in the PowerShell terminal:

```powershell
gcc -std=c11 -O2 -c external/sqlite/sqlite3.c -o external/sqlite/sqlite3.o
```

### 4. Compile the Application

```powershell
g++ -std=c++11 main.cpp src/Database.cpp src/password.cpp src/window.cpp external/sqlite/sqlite3.o -lbcrypt -mwindows -o attendance.exe
```

### 5. Run the Application

```powershell
.\attendance.exe
```

---

## 🔐 Data & Security

The application uses SQLite to store user accounts and academic information.

Password hashing is implemented using PBKDF2-HMAC-SHA256 with randomly generated salts.

The database is persistent, meaning saved records remain available after closing and reopening the application.

**Note:** Do not distribute a database containing real student information or account credentials.

---

## 🚀 Future Improvements

- Enhanced dashboard visualization.
- More intuitive navigation and user experience.
- Advanced attendance analytics.
- Improved reporting functionality.
- Automated database backup and recovery.
- Additional account management features.

---

## 🎯 Project Objectives

This project demonstrates practical implementation of:

- Object-Oriented Programming in C++.
- Windows Desktop Application Development.
- Database Management using SQLite.
- Authentication and Password Security.
- Role-Based Access Control.
- Software Design and Development.

---

## 👨‍💻 Developer

**Awais Muhammad Khan**

Computer Science Student

---

\<p align="center">
&#x20; \<strong>Student Attendance Management System\</strong>
&#x20; \<br/>
&#x20; Built with C++ | Win32 API | SQLite
&#x20; \<br/>\<br/>
&#x20; ⭐ If you find this project interesting, consider giving the repository a star!
\</p>
