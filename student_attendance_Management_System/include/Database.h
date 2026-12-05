#ifndef DATABASE_H
#define DATABASE_H

#include "../external/sqlite/sqlite3.h"
#include <string>
#include <vector>

using namespace std;

struct UserRecord
{
    int userId;
    string username;
    string fullName;
    string role;
};

struct ClassRecord
{
    int classId;
    string className;
};

struct AttendanceRecord
{
    string studentName;
    string attendanceDate;
    string status;
};

struct StudentRecord
{
    int studentId;
    int userId;
    int classId;
    string fullName;
    string username;
    string className;
};

struct MarkRecord
{
    string studentName;
    string className;
    string assessment;
    double marks;
    double total;
    string date;
};

struct MonthlyAttendanceRecord
{
    int year;
    int month;
    int present;
    int absent;
    int total;
    double percentage;
};

class Database
{
private:
    sqlite3 *db;

public:
    Database();
    ~Database();

    bool connect(const char *path);
    void close();
    bool isConnected() const;
    bool initializeTables();

    bool registerUser(const char *, const char *, const char *, const char *, int &);
    bool authenticate(const string &, const string &, UserRecord &);

    bool addClass(const string &);
    vector<ClassRecord> getClasses();

    bool addStudent(int, int);
    vector<StudentRecord> getStudents();
    vector<StudentRecord> getStudentsForTeacher(int);

    bool moveStudent(int, int);
    bool assignTeacherClass(int, int);
    vector<ClassRecord> getTeacherClasses(int);

    bool markAttendance(int, int, const string &, const string &);
    vector<AttendanceRecord> getStudentAttendance(int);
    vector<AttendanceRecord> getAllAttendance();
    vector<AttendanceRecord> getTeacherAttendance(int);

    MonthlyAttendanceRecord getMonthlyAttendance(int, int, int);

    vector<UserRecord> getUsers(const string &);
    bool setUserActive(int, bool);
    bool removeUser(int);

    bool saveMark(int, int, const string &, double, double, const string &);
    vector<MarkRecord> getMarksForStudent(int);
    vector<MarkRecord> getAllMarks();
    vector<MarkRecord> getMarksForTeacher(int);

    int getStudentIdForUser(int);
    int getCount(const string &);
};

#endif