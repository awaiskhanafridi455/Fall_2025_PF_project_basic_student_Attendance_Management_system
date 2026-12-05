# Student Attendance Management System — Professional GUI Rebuild

## Build using the correct MinGW-w64 compiler

Your computer has two `g++` programs. Do not use plain `g++` because PowerShell currently selects the old `C:\MinGW` compiler. Use this exact compiler path for every command:

`C:\mingw64\bin\g++.exe` (MinGW-w64 GCC 16.2.0)

Run these commands one at a time from this project folder in VS Code PowerShell:

```powershell
& "C:\mingw64\bin\g++.exe" -std=c++11 -c src/Database.cpp -o src/Database.o
& "C:\mingw64\bin\g++.exe" -std=c++11 -c src/password.cpp -o src/Password.o
& "C:\mingw64\bin\g++.exe" -std=c++11 -c src/window.cpp -o src/Window.o
& "C:\mingw64\bin\g++.exe" -std=c++11 -c external/sqlite/sqlite3.c -o external/sqlite/sqlite3.o
& "C:\mingw64\bin\g++.exe" -std=c++11 main.cpp src/Database.o src/Password.o src/Window.o external/sqlite/sqlite3.o -lbcrypt -mwindows -o attendance.exe
```

Then launch:

```powershell
.\attendance.exe
```

The `sqlite3.o` compile step is intentional: it rebuilds SQLite using the same compiler as the application, avoiding an object-file architecture/compiler mismatch.

## Database safety
The application uses `data/attendance.db`. Keep this file; it contains your existing accounts and records. Back it up before testing. Do not delete it.

## GUI and roles
- Admin: overview, students, teachers, classes, attendance, marks, reports.
- Teacher: overview, assigned classes, students, attendance, marks.
- Student: overview, personal attendance, marks.
- Admin class changes update the student's current class mapping without deleting attendance history.
- Teacher actions are restricted to assigned classes.
- Account removal is implemented as deactivation to preserve history and database relationships.
- Passwords are stored using the PBKDF2 security module; old plaintext records are upgraded after a successful login.

## Notes
This is a native Win32 desktop application. It uses standard Win32 controls, so the unnecessary common-controls initialization has been removed. The Windows GUI executable must be built and tested on Windows.
