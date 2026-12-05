# 🎓 Student Attendance Management System

### A Windows-Based Academic Management Application Built with C++, Win32 API & SQLite

---

## 📌 About The Project

The **Student Attendance Management System** is a desktop application developed to simplify academic administration and student record management.

Built using C++ and the Windows API, the system provides a graphical interface with role-based access for administrators, teachers, and students.

It integrates an SQLite database for persistent data storage and implements password hashing to improve account security.

The goal is to bring essential academic management operations together in one organized application.

---

## 🖥️ Application Preview


<img width="984" height="601" alt="image" src="https://github.com/user-attachments/assets/2a229dd7-d795-4f18-95d5-5ffde860bdd9" />





### 🔐 Login Interface

<img width="408" height="409" alt="image" src="https://github.com/user-attachments/assets/9a9d68e5-01ed-4ebd-ab4a-aee75eb383b3" />

### 📊 Admin Dashboard

<img width="984" height="585" alt="image" src="https://github.com/user-attachments/assets/ea56a1ab-30a7-451b-b51c-7ce70d42728b" />


### 👨‍🏫 Teacher Dashboard

<img width="985" height="584" alt="image" src="https://github.com/user-attachments/assets/03b546cf-a35c-41ba-9ab2-77c3210d5573" />


### 🎓 Student Dashboard

<img width="983" height="524" alt="image" src="https://github.com/user-attachments/assets/0fe49048-a329-4807-8a21-9d06c88dc783" />


### 📅 Attendance Management

<img width="977" height="582" alt="image" src="https://github.com/user-attachments/assets/9f59feb4-0fe3-400b-96b2-460212bc0bc8" />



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
