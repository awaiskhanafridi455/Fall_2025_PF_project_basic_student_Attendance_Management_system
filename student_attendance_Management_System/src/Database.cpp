#include "../include/Database.h"
#include "../include/password.h"
#include <iostream>
#include <cstring>
#include <sstream>
using namespace std;

Database::Database() : db(nullptr) {}
Database::~Database() { close(); }
bool Database::connect(const char *path)
{
    if (db)
        close();
    if (sqlite3_open(path, &db) != SQLITE_OK)
    {
        close();
        return false;
    }
    sqlite3_exec(db, "PRAGMA foreign_keys=ON;", nullptr, nullptr, nullptr);
    sqlite3_busy_timeout(db, 5000);
    return true;
}
void Database::close()
{
    if (db)
    {
        sqlite3_close(db);
        db = nullptr;
    }
}
bool Database::isConnected() const { return db != nullptr; }

bool Database::initializeTables()
{
    if (!db)
        return false;
    const char *sql = R"SQL(
 CREATE TABLE IF NOT EXISTS users(user_id INTEGER PRIMARY KEY AUTOINCREMENT,username TEXT UNIQUE NOT NULL,password_hash TEXT NOT NULL,role TEXT NOT NULL CHECK(role IN('admin','teacher','student')),full_name TEXT NOT NULL,is_active INTEGER NOT NULL DEFAULT 1);
 CREATE TABLE IF NOT EXISTS classes(class_id INTEGER PRIMARY KEY AUTOINCREMENT,class_name TEXT UNIQUE NOT NULL);
 CREATE TABLE IF NOT EXISTS students(student_id INTEGER PRIMARY KEY AUTOINCREMENT,user_id INTEGER UNIQUE NOT NULL,class_id INTEGER NOT NULL,FOREIGN KEY(user_id) REFERENCES users(user_id),FOREIGN KEY(class_id) REFERENCES classes(class_id));
 CREATE TABLE IF NOT EXISTS attendance(attendance_id INTEGER PRIMARY KEY AUTOINCREMENT,student_id INTEGER NOT NULL,teacher_id INTEGER NOT NULL,attendance_date TEXT NOT NULL,status TEXT NOT NULL CHECK(status IN('Present','Absent')),UNIQUE(student_id,attendance_date),FOREIGN KEY(student_id) REFERENCES students(student_id),FOREIGN KEY(teacher_id) REFERENCES users(user_id));
 CREATE TABLE IF NOT EXISTS teacher_classes(teacher_id INTEGER NOT NULL,class_id INTEGER NOT NULL,PRIMARY KEY(teacher_id,class_id),FOREIGN KEY(teacher_id) REFERENCES users(user_id),FOREIGN KEY(class_id) REFERENCES classes(class_id));
 CREATE TABLE IF NOT EXISTS student_marks(mark_id INTEGER PRIMARY KEY AUTOINCREMENT,student_id INTEGER NOT NULL,teacher_id INTEGER NOT NULL,class_id INTEGER NOT NULL,assessment_type TEXT NOT NULL CHECK(assessment_type IN('Assignment','Exam')),title TEXT NOT NULL,marks REAL NOT NULL,total REAL NOT NULL,assessment_date TEXT NOT NULL,FOREIGN KEY(student_id) REFERENCES students(student_id),FOREIGN KEY(teacher_id) REFERENCES users(user_id),FOREIGN KEY(class_id) REFERENCES classes(class_id));
 CREATE UNIQUE INDEX IF NOT EXISTS one_admin_account ON users(role) WHERE role='admin';
 )SQL";
    char *err = nullptr;
    int rc = sqlite3_exec(db, sql, nullptr, nullptr, &err);
    if (rc != SQLITE_OK)
    {
        if (err)
            sqlite3_free(err);
        return false;
    }
    return true;
}
bool Database::registerUser(const char *username, const char *password, const char *role, const char *fullName, int &id)
{
    if (!db || !username || !password || !role || !fullName)
        return false;
    string r(role);
    if (r != "admin" && r != "teacher" && r != "student")
        return false;
    if (strlen(username) < 3 || strlen(username) > 64 || strlen(password) < 8 || strlen(password) > 1024 || strlen(fullName) == 0 || strlen(fullName) > 120)
        return false;
    string hash = Password::hashPassword(password);
    if (hash.empty())
        return false;
    sqlite3_stmt *s = nullptr;
    const char *q = "INSERT INTO users(username,password_hash,role,full_name) VALUES(?,?,?,?)";
    if (sqlite3_prepare_v2(db, q, -1, &s, nullptr) != SQLITE_OK)
        return false;
    sqlite3_bind_text(s, 1, username, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(s, 2, hash.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(s, 3, role, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(s, 4, fullName, -1, SQLITE_TRANSIENT);
    bool ok = sqlite3_step(s) == SQLITE_DONE;
    if (ok)
        id = (int)sqlite3_last_insert_rowid(db);
    sqlite3_finalize(s);
    return ok;
}
bool Database::authenticate(const string &username, const string &password, UserRecord &u)
{
    if (!db || username.empty() || password.empty())
        return false;
    sqlite3_stmt *s = nullptr;
    const char *q = "SELECT user_id,username,full_name,role,password_hash FROM users WHERE username=? AND is_active=1";
    if (sqlite3_prepare_v2(db, q, -1, &s, nullptr) != SQLITE_OK)
        return false;
    sqlite3_bind_text(s, 1, username.c_str(), -1, SQLITE_TRANSIENT);
    bool ok = false;
    if (sqlite3_step(s) == SQLITE_ROW)
    {
        u.userId = sqlite3_column_int(s, 0);
        u.username = (const char *)sqlite3_column_text(s, 1);
        u.fullName = (const char *)sqlite3_column_text(s, 2);
        u.role = (const char *)sqlite3_column_text(s, 3);
        string stored = (const char *)sqlite3_column_text(s, 4);
        ok = Password::verifyPassword(password, stored);
        if (!ok && stored == password)
        {
            string h = Password::hashPassword(password);
            sqlite3_stmt *t = nullptr;
            if (!h.empty() && sqlite3_prepare_v2(db, "UPDATE users SET password_hash=? WHERE user_id=?", -1, &t, nullptr) == SQLITE_OK)
            {
                sqlite3_bind_text(t, 1, h.c_str(), -1, SQLITE_TRANSIENT);
                sqlite3_bind_int(t, 2, u.userId);
                ok = sqlite3_step(t) == SQLITE_DONE;
                sqlite3_finalize(t);
            }
        }
    }
    sqlite3_finalize(s);
    return ok;
}
bool Database::addClass(const string &n)
{
    if (!db || n.empty())
        return false;
    sqlite3_stmt *s = nullptr;
    if (sqlite3_prepare_v2(db, "INSERT INTO classes(class_name) VALUES(?)", -1, &s, nullptr) != SQLITE_OK)
        return false;
    sqlite3_bind_text(s, 1, n.c_str(), -1, SQLITE_TRANSIENT);
    bool ok = sqlite3_step(s) == SQLITE_DONE;
    sqlite3_finalize(s);
    return ok;
}
vector<ClassRecord> Database::getClasses()
{
    vector<ClassRecord> v;
    if (!db)
        return v;
    sqlite3_stmt *s = nullptr;
    if (sqlite3_prepare_v2(db, "SELECT class_id,class_name FROM classes ORDER BY class_name", -1, &s, nullptr) != SQLITE_OK)
        return v;
    while (sqlite3_step(s) == SQLITE_ROW)
    {
        ClassRecord r;
        r.classId = sqlite3_column_int(s, 0);
        r.className = (const char *)sqlite3_column_text(s, 1);
        v.push_back(r);
    }
    sqlite3_finalize(s);
    return v;
}
bool Database::addStudent(int uid, int cid)
{
    if (!db)
        return false;
    sqlite3_stmt *s = nullptr;
    if (sqlite3_prepare_v2(db, "INSERT INTO students(user_id,class_id) VALUES(?,?)", -1, &s, nullptr) != SQLITE_OK)
        return false;
    sqlite3_bind_int(s, 1, uid);
    sqlite3_bind_int(s, 2, cid);
    bool ok = sqlite3_step(s) == SQLITE_DONE;
    sqlite3_finalize(s);
    return ok;
}
vector<StudentRecord> Database::getStudents()
{
    vector<StudentRecord> v;
    if (!db)
        return v;
    const char *q = "SELECT s.student_id,s.user_id,s.class_id,u.full_name,u.username,c.class_name FROM students s JOIN users u ON u.user_id=s.user_id JOIN classes c ON c.class_id=s.class_id WHERE u.is_active=1 ORDER BY u.full_name";
    sqlite3_stmt *s = nullptr;
    if (sqlite3_prepare_v2(db, q, -1, &s, nullptr) != SQLITE_OK)
        return v;
    while (sqlite3_step(s) == SQLITE_ROW)
    {
        StudentRecord r;
        r.studentId = sqlite3_column_int(s, 0);
        r.userId = sqlite3_column_int(s, 1);
        r.classId = sqlite3_column_int(s, 2);
        r.fullName = (const char *)sqlite3_column_text(s, 3);
        r.username = (const char *)sqlite3_column_text(s, 4);
        r.className = (const char *)sqlite3_column_text(s, 5);
        v.push_back(r);
    }
    sqlite3_finalize(s);
    return v;
}
vector<StudentRecord> Database::getStudentsForTeacher(int tid)
{
    vector<StudentRecord> v;
    if (!db)
        return v;
    sqlite3_stmt *s = nullptr;
    const char *q = "SELECT DISTINCT st.student_id,st.user_id,st.class_id,u.full_name,u.username,c.class_name FROM students st JOIN users u ON u.user_id=st.user_id JOIN classes c ON c.class_id=st.class_id JOIN teacher_classes tc ON tc.class_id=st.class_id WHERE tc.teacher_id=? AND u.is_active=1 ORDER BY u.full_name";
    if (sqlite3_prepare_v2(db, q, -1, &s, nullptr) != SQLITE_OK)
        return v;
    sqlite3_bind_int(s, 1, tid);
    while (sqlite3_step(s) == SQLITE_ROW)
    {
        StudentRecord r;
        r.studentId = sqlite3_column_int(s, 0);
        r.userId = sqlite3_column_int(s, 1);
        r.classId = sqlite3_column_int(s, 2);
        r.fullName = (const char *)sqlite3_column_text(s, 3);
        r.username = (const char *)sqlite3_column_text(s, 4);
        r.className = (const char *)sqlite3_column_text(s, 5);
        v.push_back(r);
    }
    sqlite3_finalize(s);
    return v;
}
bool Database::moveStudent(int sid, int cid)
{
    if (!db)
        return false;
    sqlite3_stmt *s = nullptr;
    if (sqlite3_prepare_v2(db, "UPDATE students SET class_id=? WHERE student_id=?", -1, &s, nullptr) != SQLITE_OK)
        return false;
    sqlite3_bind_int(s, 1, cid);
    sqlite3_bind_int(s, 2, sid);
    bool ok = sqlite3_step(s) == SQLITE_DONE && sqlite3_changes(db) > 0;
    sqlite3_finalize(s);
    return ok;
}
bool Database::assignTeacherClass(int tid, int cid)
{
    if (!db)
        return false;
    sqlite3_stmt *s = nullptr;
    if (sqlite3_prepare_v2(db, "SELECT 1 FROM users WHERE user_id=? AND role='teacher' AND is_active=1", -1, &s, nullptr) != SQLITE_OK)
        return false;
    sqlite3_bind_int(s, 1, tid);
    bool teacherExists = sqlite3_step(s) == SQLITE_ROW;
    sqlite3_finalize(s);
    if (!teacherExists)
        return false;
    if (sqlite3_prepare_v2(db, "SELECT 1 FROM classes WHERE class_id=?", -1, &s, nullptr) != SQLITE_OK)
        return false;
    sqlite3_bind_int(s, 1, cid);
    bool classExists = sqlite3_step(s) == SQLITE_ROW;
    sqlite3_finalize(s);
    if (!classExists)
        return false;
    if (sqlite3_exec(db, "BEGIN IMMEDIATE", nullptr, nullptr, nullptr) != SQLITE_OK)
        return false;
    if (sqlite3_prepare_v2(db, "DELETE FROM teacher_classes WHERE class_id=?", -1, &s, nullptr) != SQLITE_OK)
    {
        sqlite3_exec(db, "ROLLBACK", nullptr, nullptr, nullptr);
        return false;
    }
    sqlite3_bind_int(s, 1, cid);
    bool ok = sqlite3_step(s) == SQLITE_DONE;
    sqlite3_finalize(s);
    if (ok && sqlite3_prepare_v2(db, "INSERT INTO teacher_classes(teacher_id,class_id) VALUES(?,?)", -1, &s, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_int(s, 1, tid);
        sqlite3_bind_int(s, 2, cid);
        ok = sqlite3_step(s) == SQLITE_DONE;
        sqlite3_finalize(s);
    }
    else
        ok = false;
    sqlite3_exec(db, ok ? "COMMIT" : "ROLLBACK", nullptr, nullptr, nullptr);
    return ok;
}
vector<ClassRecord> Database::getTeacherClasses(int tid)
{
    vector<ClassRecord> v;
    if (!db)
        return v;
    sqlite3_stmt *s = nullptr;
    if (sqlite3_prepare_v2(db, "SELECT c.class_id,c.class_name FROM classes c JOIN teacher_classes t ON t.class_id=c.class_id WHERE t.teacher_id=? ORDER BY c.class_name", -1, &s, nullptr) != SQLITE_OK)
        return v;
    sqlite3_bind_int(s, 1, tid);
    while (sqlite3_step(s) == SQLITE_ROW)
    {
        ClassRecord r;
        r.classId = sqlite3_column_int(s, 0);
        r.className = (const char *)sqlite3_column_text(s, 1);
        v.push_back(r);
    }
    sqlite3_finalize(s);
    return v;
}
bool Database::markAttendance(int sid, int tid, const string &date, const string &status)
{
    if (!db || (status != "Present" && status != "Absent"))
        return false;
    sqlite3_stmt *s = nullptr;
    const char *check = "SELECT 1 FROM students s JOIN teacher_classes t ON t.class_id=s.class_id JOIN users u ON u.user_id=t.teacher_id WHERE s.student_id=? AND t.teacher_id=? AND u.is_active=1";
    if (sqlite3_prepare_v2(db, check, -1, &s, nullptr) != SQLITE_OK)
        return false;
    sqlite3_bind_int(s, 1, sid);
    sqlite3_bind_int(s, 2, tid);
    bool allowed = sqlite3_step(s) == SQLITE_ROW;
    sqlite3_finalize(s);
    if (!allowed)
        return false;
    const char *q = "INSERT INTO attendance(student_id,teacher_id,attendance_date,status) VALUES(?,?,?,?) ON CONFLICT(student_id,attendance_date) DO UPDATE SET teacher_id=excluded.teacher_id,status=excluded.status";
    if (sqlite3_prepare_v2(db, q, -1, &s, nullptr) != SQLITE_OK)
        return false;
    sqlite3_bind_int(s, 1, sid);
    sqlite3_bind_int(s, 2, tid);
    sqlite3_bind_text(s, 3, date.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(s, 4, status.c_str(), -1, SQLITE_TRANSIENT);
    bool ok = sqlite3_step(s) == SQLITE_DONE;
    sqlite3_finalize(s);
    return ok;
}
vector<AttendanceRecord> Database::getStudentAttendance(int sid)
{
    vector<AttendanceRecord> v;
    if (!db)
        return v;
    sqlite3_stmt *s = nullptr;
    const char *q = "SELECT u.full_name,a.attendance_date,a.status FROM attendance a JOIN students s ON s.student_id=a.student_id JOIN users u ON u.user_id=s.user_id WHERE s.student_id=? ORDER BY a.attendance_date DESC";
    if (sqlite3_prepare_v2(db, q, -1, &s, nullptr) != SQLITE_OK)
        return v;
    sqlite3_bind_int(s, 1, sid);
    while (sqlite3_step(s) == SQLITE_ROW)
    {
        AttendanceRecord r;
        r.studentName = (const char *)sqlite3_column_text(s, 0);
        r.attendanceDate = (const char *)sqlite3_column_text(s, 1);
        r.status = (const char *)sqlite3_column_text(s, 2);
        v.push_back(r);
    }
    sqlite3_finalize(s);
    return v;
}
vector<AttendanceRecord> Database::getAllAttendance()
{
    vector<AttendanceRecord> v;
    if (!db)
        return v;
    sqlite3_stmt *s = nullptr;
    const char *q = "SELECT u.full_name,a.attendance_date,a.status FROM attendance a JOIN students s ON s.student_id=a.student_id JOIN users u ON u.user_id=s.user_id ORDER BY a.attendance_date DESC LIMIT 100";
    if (sqlite3_prepare_v2(db, q, -1, &s, nullptr) != SQLITE_OK)
        return v;
    while (sqlite3_step(s) == SQLITE_ROW)
    {
        AttendanceRecord r;
        r.studentName = (const char *)sqlite3_column_text(s, 0);
        r.attendanceDate = (const char *)sqlite3_column_text(s, 1);
        r.status = (const char *)sqlite3_column_text(s, 2);
        v.push_back(r);
    }
    sqlite3_finalize(s);
    return v;
}
vector<AttendanceRecord> Database::getTeacherAttendance(int tid)
{
    vector<AttendanceRecord> v;

    if (!db || tid <= 0)
        return v;

    sqlite3_stmt *s = nullptr;

    const char *q =
        "SELECT u.full_name, a.attendance_date, a.status "
        "FROM attendance a "
        "JOIN students st ON st.student_id=a.student_id "
        "JOIN users u ON u.user_id=st.user_id "
        "WHERE a.teacher_id=? "
        "ORDER BY a.attendance_date DESC "
        "LIMIT 500";

    if (sqlite3_prepare_v2(db, q, -1, &s, nullptr) != SQLITE_OK)
        return v;

    sqlite3_bind_int(s, 1, tid);

    while (sqlite3_step(s) == SQLITE_ROW)
    {
        AttendanceRecord r;

        r.studentName = (const char *)sqlite3_column_text(s, 0);
        r.attendanceDate = (const char *)sqlite3_column_text(s, 1);
        r.status = (const char *)sqlite3_column_text(s, 2);

        v.push_back(r);
    }

    sqlite3_finalize(s);
    return v;
}
vector<UserRecord> Database::getUsers(const string &role)
{
    vector<UserRecord> v;
    if (!db)
        return v;
    sqlite3_stmt *s = nullptr;
    const char *q = "SELECT user_id,username,full_name,role FROM users WHERE role=? AND is_active=1 ORDER BY full_name";
    if (sqlite3_prepare_v2(db, q, -1, &s, nullptr) != SQLITE_OK)
        return v;
    sqlite3_bind_text(s, 1, role.c_str(), -1, SQLITE_TRANSIENT);
    while (sqlite3_step(s) == SQLITE_ROW)
    {
        UserRecord r;
        r.userId = sqlite3_column_int(s, 0);
        r.username = (const char *)sqlite3_column_text(s, 1);
        r.fullName = (const char *)sqlite3_column_text(s, 2);
        r.role = (const char *)sqlite3_column_text(s, 3);
        v.push_back(r);
    }
    sqlite3_finalize(s);
    return v;
}
bool Database::setUserActive(int id, bool active)
{
    if (!db)
        return false;
    sqlite3_stmt *s = nullptr;
    if (sqlite3_prepare_v2(db, "UPDATE users SET is_active=? WHERE user_id=? AND role!='admin'", -1, &s, nullptr) != SQLITE_OK)
        return false;
    sqlite3_bind_int(s, 1, active ? 1 : 0);
    sqlite3_bind_int(s, 2, id);
    bool ok = sqlite3_step(s) == SQLITE_DONE && sqlite3_changes(db) > 0;
    sqlite3_finalize(s);
    return ok;
}
bool Database::removeUser(int id) { return setUserActive(id, false); }
bool Database::saveMark(int sid, int tid, const string &type, double marks, double total, const string &title)
{
    if (!db || marks < 0 || total <= 0 || marks > total || (type != "Assignment" && type != "Exam") || title.empty())
        return false;
    sqlite3_stmt *s = nullptr;
    const char *q = "SELECT s.class_id FROM students s JOIN teacher_classes t ON t.class_id=s.class_id WHERE s.student_id=? AND t.teacher_id=?";
    if (sqlite3_prepare_v2(db, q, -1, &s, nullptr) != SQLITE_OK)
        return false;
    sqlite3_bind_int(s, 1, sid);
    sqlite3_bind_int(s, 2, tid);
    if (sqlite3_step(s) != SQLITE_ROW)
    {
        sqlite3_finalize(s);
        return false;
    }
    int cid = sqlite3_column_int(s, 0);
    sqlite3_finalize(s);
    if (sqlite3_prepare_v2(db, "INSERT INTO student_marks(student_id,teacher_id,class_id,assessment_type,title,marks,total,assessment_date) VALUES(?,?,?,?,?,?,?,date('now'))", -1, &s, nullptr) != SQLITE_OK)
        return false;
    sqlite3_bind_int(s, 1, sid);
    sqlite3_bind_int(s, 2, tid);
    sqlite3_bind_int(s, 3, cid);
    sqlite3_bind_text(s, 4, type.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(s, 5, title.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(s, 6, marks);
    sqlite3_bind_double(s, 7, total);
    bool ok = sqlite3_step(s) == SQLITE_DONE;
    sqlite3_finalize(s);
    return ok;
}
vector<MarkRecord> Database::getMarksForStudent(int sid)
{
    vector<MarkRecord> v;
    if (!db)
        return v;
    sqlite3_stmt *s = nullptr;
    const char *q = "SELECT u.full_name,c.class_name,m.assessment_type||': '||m.title,m.marks,m.total,m.assessment_date FROM student_marks m JOIN students s ON s.student_id=m.student_id JOIN users u ON u.user_id=s.user_id JOIN classes c ON c.class_id=m.class_id WHERE m.student_id=? ORDER BY m.mark_id DESC";
    if (sqlite3_prepare_v2(db, q, -1, &s, nullptr) != SQLITE_OK)
        return v;
    sqlite3_bind_int(s, 1, sid);
    while (sqlite3_step(s) == SQLITE_ROW)
    {
        MarkRecord r;
        r.studentName = (const char *)sqlite3_column_text(s, 0);
        r.className = (const char *)sqlite3_column_text(s, 1);
        r.assessment = (const char *)sqlite3_column_text(s, 2);
        r.marks = sqlite3_column_double(s, 3);
        r.total = sqlite3_column_double(s, 4);
        r.date = (const char *)sqlite3_column_text(s, 5);
        v.push_back(r);
    }
    sqlite3_finalize(s);
    return v;
}
vector<MarkRecord> Database::getAllMarks()
{
    vector<MarkRecord> v;
    if (!db)
        return v;
    sqlite3_stmt *s = nullptr;
    const char *q = "SELECT u.full_name,c.class_name,m.assessment_type||': '||m.title,m.marks,m.total,m.assessment_date FROM student_marks m JOIN students s ON s.student_id=m.student_id JOIN users u ON u.user_id=s.user_id JOIN classes c ON c.class_id=m.class_id ORDER BY m.mark_id DESC LIMIT 100";
    if (sqlite3_prepare_v2(db, q, -1, &s, nullptr) != SQLITE_OK)
        return v;
    while (sqlite3_step(s) == SQLITE_ROW)
    {
        MarkRecord r;
        r.studentName = (const char *)sqlite3_column_text(s, 0);
        r.className = (const char *)sqlite3_column_text(s, 1);
        r.assessment = (const char *)sqlite3_column_text(s, 2);
        r.marks = sqlite3_column_double(s, 3);
        r.total = sqlite3_column_double(s, 4);
        r.date = (const char *)sqlite3_column_text(s, 5);
        v.push_back(r);
    }
    sqlite3_finalize(s);
    return v;
}
int Database::getStudentIdForUser(int uid)
{
    if (!db)
        return 0;
    sqlite3_stmt *s = nullptr;
    if (sqlite3_prepare_v2(db, "SELECT student_id FROM students WHERE user_id=?", -1, &s, nullptr) != SQLITE_OK)
        return 0;
    sqlite3_bind_int(s, 1, uid);
    int id = sqlite3_step(s) == SQLITE_ROW ? sqlite3_column_int(s, 0) : 0;
    sqlite3_finalize(s);
    return id;
}
int Database::getCount(const string &table)
{
    if (!db)
        return 0;
    string q;
    if (table == "students")
        q = "SELECT COUNT(*) FROM students s JOIN users u ON u.user_id=s.user_id WHERE u.is_active=1";
    else if (table == "teachers")
        q = "SELECT COUNT(*) FROM users WHERE role='teacher' AND is_active=1";
    else if (table == "classes")
        q = "SELECT COUNT(*) FROM classes";
    else if (table == "attendance")
        q = "SELECT COUNT(*) FROM attendance WHERE attendance_date=date('now')";
    else
        return 0;
    sqlite3_stmt *s = nullptr;
    if (sqlite3_prepare_v2(db, q.c_str(), -1, &s, nullptr) != SQLITE_OK)
        return 0;
    int n = sqlite3_step(s) == SQLITE_ROW ? sqlite3_column_int(s, 0) : 0;
    sqlite3_finalize(s);
    return n;
}

MonthlyAttendanceRecord Database::getMonthlyAttendance(int sid, int year, int month)
{
    MonthlyAttendanceRecord result = {};
    result.year = year;
    result.month = month;

    if (!db || sid <= 0 || year < 2000 || year > 2100 || month < 1 || month > 12)
        return result;

    sqlite3_stmt *s = nullptr;

    const char *q =
        "SELECT "
        "SUM(CASE WHEN status='Present' THEN 1 ELSE 0 END), "
        "SUM(CASE WHEN status='Absent' THEN 1 ELSE 0 END), "
        "COUNT(*) "
        "FROM attendance "
        "WHERE student_id=? "
        "AND strftime('%Y', attendance_date)=? "
        "AND strftime('%m', attendance_date)=?";

    if (sqlite3_prepare_v2(db, q, -1, &s, nullptr) != SQLITE_OK)
        return result;

    string y = to_string(year);
    string m = month < 10 ? "0" + to_string(month) : to_string(month);

    sqlite3_bind_int(s, 1, sid);
    sqlite3_bind_text(s, 2, y.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(s, 3, m.c_str(), -1, SQLITE_TRANSIENT);

    if (sqlite3_step(s) == SQLITE_ROW)
    {
        result.present = sqlite3_column_int(s, 0);
        result.absent = sqlite3_column_int(s, 1);
        result.total = sqlite3_column_int(s, 2);

        if (result.total > 0)
        {
            result.percentage =
                (static_cast<double>(result.present) / result.total) * 100.0;
        }
    }

    sqlite3_finalize(s);
    return result;
}

vector<MarkRecord> Database::getMarksForTeacher(int tid)
{
    vector<MarkRecord> v;

    if (!db || tid <= 0)
        return v;

    sqlite3_stmt *s = nullptr;

    const char *q =
        "SELECT u.full_name, c.class_name, "
        "m.assessment_type || ': ' || m.title, "
        "m.marks, m.total, m.assessment_date "
        "FROM student_marks m "
        "JOIN students st ON st.student_id=m.student_id "
        "JOIN users u ON u.user_id=st.user_id "
        "JOIN classes c ON c.class_id=m.class_id "
        "WHERE m.teacher_id=? "
        "ORDER BY m.assessment_date DESC, m.mark_id DESC "
        "LIMIT 500";

    if (sqlite3_prepare_v2(db, q, -1, &s, nullptr) != SQLITE_OK)
        return v;

    sqlite3_bind_int(s, 1, tid);

    while (sqlite3_step(s) == SQLITE_ROW)
    {
        MarkRecord r;

        r.studentName = (const char *)sqlite3_column_text(s, 0);
        r.className = (const char *)sqlite3_column_text(s, 1);
        r.assessment = (const char *)sqlite3_column_text(s, 2);
        r.marks = sqlite3_column_double(s, 3);
        r.total = sqlite3_column_double(s, 4);
        r.date = (const char *)sqlite3_column_text(s, 5);

        v.push_back(r);
    }

    sqlite3_finalize(s);
    return v;
}