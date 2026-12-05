#include "../include/window.h"
#include <windows.h>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <cctype>
using namespace std;

enum
{
    ID_LOGIN = 101,
    ID_SETUP = 102,
    ID_USERNAME = 103,
    ID_PASSWORD = 104,
    ID_FULLNAME = 105,
    ID_NAV_BASE = 200,
    ID_ACTION_BASE = 300,
    ID_NAME = 401,
    ID_USER = 402,
    ID_PASS = 403,
    ID_ROLE = 404,
    ID_CLASS = 405,
    ID_STUDENT = 406,
    ID_DATE = 407,
    ID_STATUS = 408,
    ID_MARKTITLE = 409,
    ID_MARKS = 410,
    ID_TOTAL = 411,
    ID_LIST = 412,
    ID_HEADER_TITLE = 500,
    ID_HEADER_USER = 501
};
static HFONT gFont = nullptr;
static HBRUSH gBack = nullptr, gPanel = nullptr, gInput = nullptr;
static const COLORREF NAVY = RGB(15, 23, 42), PANEL = RGB(30, 41, 59), BLUE = RGB(37, 99, 235), TEXT = RGB(226, 232, 240), MUTED = RGB(148, 163, 184);
static void setFont(HWND h)
{
    if (!gFont)
        gFont = CreateFontA(17, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Segoe UI");
    SendMessageA(h, WM_SETFONT, (WPARAM)gFont, TRUE);
}
static HWND ctl(HWND p, const char *cls, const char *text, DWORD style, int x, int y, int w, int h, int id = 0)
{
    HWND a = CreateWindowExA(0, cls, text, WS_CHILD | WS_VISIBLE | style, x, y, w, h, p, (HMENU)(INT_PTR)id, GetModuleHandleA(nullptr), nullptr);
    setFont(a);
    return a;
}
static string num(int n)
{
    ostringstream s;
    s << n;
    return s.str();
}
Application::Application() : loginWindow(nullptr), dashboardWindow(nullptr), usernameEdit(nullptr), passwordEdit(nullptr), fullNameEdit(nullptr), nameEdit(nullptr), userEdit(nullptr), passEdit(nullptr), roleCombo(nullptr), classEdit(nullptr), studentEdit(nullptr), dateEdit(nullptr), statusCombo(nullptr), markTitleEdit(nullptr), markValueEdit(nullptr), markTotalEdit(nullptr), listBox(nullptr), setupMode(false), page(0) {}
bool Application::registerWindowClasses(HINSTANCE h)
{
    WNDCLASSA w = {};
    w.lpfnWndProc = LoginProc;
    w.hInstance = h;
    w.lpszClassName = "AttendanceLoginWindow";
    w.hCursor = LoadCursor(nullptr, IDC_ARROW);
    w.hbrBackground = CreateSolidBrush(NAVY);
    if (!RegisterClassA(&w) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
        return false;
    w.lpfnWndProc = DashboardProc;
    w.lpszClassName = "AttendanceDashboardWindow";
    w.hbrBackground = CreateSolidBrush(NAVY);
    if (!RegisterClassA(&w) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
        return false;
    return true;
}
int Application::run(HINSTANCE h, int show)
{
    gBack = CreateSolidBrush(NAVY);
    gPanel = CreateSolidBrush(PANEL);
    gInput = CreateSolidBrush(PANEL);
    if (!registerWindowClasses(h))
        return 1;
    if (!database.connect("data/attendance.db") || !database.initializeTables())
    {
        MessageBoxA(nullptr, "Database could not be opened or upgraded.", "Attendance Manager", MB_ICONERROR);
        return 1;
    }
    setupMode = database.getUsers("admin").empty();
    loginWindow = CreateWindowExA(0, "AttendanceLoginWindow", setupMode ? "Create administrator" : "Attendance Manager", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT, 520, 520, nullptr, nullptr, h, this);
    if (!loginWindow)
        return 1;
    ShowWindow(loginWindow, show);
    UpdateWindow(loginWindow);
    MSG m;
    while (GetMessageA(&m, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    return (int)m.wParam;
}
LRESULT CALLBACK Application::LoginProc(HWND h, UINT m, WPARAM w, LPARAM l)
{
    Application *a = (Application *)GetWindowLongPtrA(h, GWLP_USERDATA);
    if (m == WM_NCCREATE)
    {
        a = (Application *)((CREATESTRUCTA *)l)->lpCreateParams;
        SetWindowLongPtrA(h, GWLP_USERDATA, (LONG_PTR)a);
    }
    if (!a)
        return DefWindowProcA(h, m, w, l);
    if (m == WM_CREATE)
    {
        a->createLoginControls(h);
        return 0;
    }
    if (m == WM_COMMAND)
    {
        if (LOWORD(w) == ID_LOGIN)
            a->login();
        if (LOWORD(w) == ID_SETUP)
            a->createInitialAdmin();
        return 0;
    }
    if (m == WM_CTLCOLORSTATIC || m == WM_CTLCOLOREDIT)
    {
        HDC dc = (HDC)w;
        SetTextColor(dc, TEXT);
        SetBkColor(dc, NAVY);
        return (LRESULT)gBack;
    }
    if (m == WM_DESTROY)
    {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(h, m, w, l);
}
void Application::createLoginControls(HWND h)
{
    ctl(h, "STATIC", "ATTENDANCE MANAGER", 0, 42, 35, 420, 45);
    ctl(h, "STATIC", setupMode ? "Create your first administrator account" : "Sign in to your account", 0, 42, 90, 420, 30);
    ctl(h, "STATIC", "Username", 0, 42, 150, 400, 24);
    usernameEdit = ctl(h, "EDIT", "", WS_BORDER | ES_AUTOHSCROLL, 42, 176, 420, 34, ID_USERNAME);
    ctl(h, "STATIC", "Password", 0, 42, 226, 400, 24);
    passwordEdit = ctl(h, "EDIT", "", WS_BORDER | ES_PASSWORD | ES_AUTOHSCROLL, 42, 252, 420, 34, ID_PASSWORD);
    if (setupMode)
    {
        ctl(h, "STATIC", "Full name", 0, 42, 302, 400, 24);
        fullNameEdit = ctl(h, "EDIT", "", WS_BORDER | ES_AUTOHSCROLL, 42, 328, 420, 34, ID_FULLNAME);
    }
    ctl(h, "BUTTON", setupMode ? "CREATE ADMIN" : "LOGIN", BS_DEFPUSHBUTTON, 42, setupMode ? 390 : 320, 420, 42, setupMode ? ID_SETUP : ID_LOGIN);
}
void Application::createInitialAdmin()
{
    char u[256] = {}, p[256] = {}, n[256] = {};
    GetWindowTextA(usernameEdit, u, 256);
    GetWindowTextA(passwordEdit, p, 256);
    GetWindowTextA(fullNameEdit, n, 256);
    int id = 0;
    if (strlen(p) < 8 || !database.registerUser(u, p, "admin", n, id))
    {
        MessageBoxA(loginWindow, "Check the fields. Username must be unique and password at least 8 characters.", "Could not create account", MB_ICONWARNING);
        return;
    }
    MessageBoxA(loginWindow, "Administrator created. Please sign in.", "Ready", MB_ICONINFORMATION);
    HWND child = GetWindow(loginWindow, GW_CHILD);
    while (child)
    {
        HWND next = GetWindow(child, GW_HWNDNEXT);
        DestroyWindow(child);
        child = next;
    }
    setupMode = false;
    SetWindowTextA(loginWindow, "Attendance Manager");
    SetWindowPos(loginWindow, nullptr, 0, 0, 520, 440, SWP_NOMOVE | SWP_NOZORDER);
    usernameEdit = nullptr;
    passwordEdit = nullptr;
    fullNameEdit = nullptr;
    createLoginControls(loginWindow);
}
void Application::login()
{
    char u[256] = {}, p[256] = {};
    GetWindowTextA(usernameEdit, u, 256);
    GetWindowTextA(passwordEdit, p, 256);
    if (!database.authenticate(u, p, currentUser))
    {
        MessageBoxA(loginWindow, "Login failed. Check your details or contact the administrator.", "Sign in", MB_ICONWARNING);
        SetWindowTextA(passwordEdit, "");
        return;
    }
    openDashboard();
}
void Application::openDashboard()
{
    dashboardWindow = CreateWindowExA(0, "AttendanceDashboardWindow", "Attendance Manager", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT, 1240, 820, nullptr, nullptr, GetModuleHandleA(nullptr), this);
    ShowWindow(loginWindow, SW_HIDE);
    ShowWindow(dashboardWindow, SW_SHOW);
    UpdateWindow(dashboardWindow);
}
LRESULT CALLBACK Application::DashboardProc(HWND h, UINT m, WPARAM w, LPARAM l)
{
    Application *a = (Application *)GetWindowLongPtrA(h, GWLP_USERDATA);
    if (m == WM_NCCREATE)
    {
        a = (Application *)((CREATESTRUCTA *)l)->lpCreateParams;
        SetWindowLongPtrA(h, GWLP_USERDATA, (LONG_PTR)a);
    }
    if (!a)
        return DefWindowProcA(h, m, w, l);
    if (m == WM_NCCREATE)
    {
        a->dashboardWindow = h;
    }
    if (m == WM_CREATE)
    {
        a->createDashboardControls(h);
        return 0;
    }
    if (m == WM_COMMAND)
    {
        int id = LOWORD(w);
        if (id >= ID_NAV_BASE && id < ID_NAV_BASE + 20)
        {
            int pg = id - ID_NAV_BASE;
            int logoutPage = a->currentUser.role == "admin" ? 7 : (a->currentUser.role == "teacher" ? 5 : 3);
            if (pg == logoutPage)
                a->logout();
            else
                a->showPage(pg);
            return 0;
        }
        if (id >= ID_ACTION_BASE && id < ID_ACTION_BASE + 20)
        {
            a->handleAction(id - ID_ACTION_BASE);
            return 0;
        }
        return 0;
    }
    if (m == WM_ERASEBKGND)
    {
        HDC dc = (HDC)w;
        RECT rc;
        GetClientRect(h, &rc);
        FillRect(dc, &rc, gBack);
        return 1;
    }
    if (m == WM_PAINT)
    {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(h, &ps);
        EndPaint(h, &ps);
        return 0;
    }
    if (m == WM_CTLCOLORSTATIC || m == WM_CTLCOLOREDIT || m == WM_CTLCOLORLISTBOX)
    {
        HDC dc = (HDC)w;
        SetTextColor(dc, TEXT);
        SetBkColor(dc, (m == WM_CTLCOLOREDIT || m == WM_CTLCOLORLISTBOX) ? PANEL : NAVY);
        return (LRESULT)((m == WM_CTLCOLORSTATIC) ? gBack : gPanel);
    }
    if (m == WM_CLOSE)
    {
        a->logout();
        return 0;
    }
    return DefWindowProcA(h, m, w, l);
}
void Application::createDashboardControls(HWND h)
{
    ctl(h, "STATIC", "ATTENDANCE MANAGER", 0, 22, 18, 260, 34, ID_HEADER_TITLE);
    string role = currentUser.role;
    role[0] = (char)toupper(role[0]);
    ctl(h, "STATIC", ("Signed in: " + currentUser.fullName + "   |   " + role).c_str(), 0, 800, 20, 390, 30, ID_HEADER_USER);
    const char *admin[] = {"Overview", "Students", "Teachers", "Classes", "Attendance", "Marks", "Reports", "Logout"};
    const char *teacher[] = {"Overview", "My Classes", "Students", "Attendance", "Marks", "Logout"};
    const char *student[] = {"Overview", "My Attendance", "My Marks", "Logout"};
    const char **items = currentUser.role == "admin" ? admin : (currentUser.role == "teacher" ? teacher : student);
    int count = currentUser.role == "admin" ? 8 : (currentUser.role == "teacher" ? 6 : 4);
    for (int i = 0; i < count; i++)
        ctl(h, "BUTTON", items[i], BS_FLAT, 22, 75 + i * 48, 180, 38, ID_NAV_BASE + i);
    showPage(0);
}
void Application::showPage(int p)
{
    HWND h = dashboardWindow;
    if (!h)
        return;

    int maxPage = currentUser.role == "admin" ? 6 : (currentUser.role == "teacher" ? 4 : 2);
    if (p < 0 || p > maxPage)
        return;
    page = p;

    HWND c = GetWindow(h, GW_CHILD);
    while (c)
    {
        HWND next = GetWindow(c, GW_HWNDNEXT);
        int id = GetDlgCtrlID(c);
        bool isNavigation = (id >= ID_NAV_BASE && id < ID_NAV_BASE + 20);
        bool isHeader = (id == ID_HEADER_TITLE || id == ID_HEADER_USER);
        if (!isNavigation && !isHeader)
            ShowWindow(c, SW_HIDE);
        c = next;
    }

    nameEdit = nullptr;
    userEdit = nullptr;
    passEdit = nullptr;
    roleCombo = nullptr;
    classEdit = nullptr;
    studentEdit = nullptr;
    dateEdit = nullptr;
    statusCombo = nullptr;
    markTitleEdit = nullptr;
    markValueEdit = nullptr;
    markTotalEdit = nullptr;
    listBox = nullptr;

    string title;
    if (currentUser.role == "admin")
    {
        const char *t[] = {"Dashboard Overview", "Student Management", "Teacher Management", "Class Management", "Attendance Oversight", "Marks & Assessments", "Reports", ""};
        title = t[p < 8 ? p : 0];
    }
    else if (currentUser.role == "teacher")
    {
        const char *t[] = {"Teacher Dashboard", "My Assigned Classes", "Students in My Classes", "Update Attendance", "Assignments & Exams", ""};
        title = t[p < 6 ? p : 0];
    }
    else
    {
        const char *t[] = {"Student Dashboard", "Attendance History", "Marks & Results", ""};
        title = t[p < 4 ? p : 0];
    }
    ctl(h, "STATIC", title.c_str(), 0, 230, 82, 900, 42);
    if (p == 0)
    {
        ctl(h, "STATIC", ("Welcome back, " + currentUser.fullName).c_str(), 0, 230, 135, 900, 35);
        if (currentUser.role == "admin")
        {
            string a = "TOTAL STUDENTS   " + num(database.getCount("students")) + "       TOTAL TEACHERS   " + num(database.getCount("teachers")) + "       CLASSES   " + num(database.getCount("classes")) + "       TODAY'S ATTENDANCE   " + num(database.getCount("attendance"));
            ctl(h, "STATIC", a.c_str(), 0, 230, 195, 930, 70);
            ctl(h, "STATIC", "Manage school accounts, classes, teacher assignments, attendance and academic reports.", 0, 230, 290, 900, 50);
        }
        else if (currentUser.role == "teacher")
        {
            vector<ClassRecord> cs = database.getTeacherClasses(currentUser.userId);
            ctl(h, "STATIC", ("ASSIGNED CLASSES   " + num((int)cs.size())).c_str(), 0, 230, 195, 900, 45);
            ctl(h, "STATIC", "Record attendance and add assignment or exam marks for students in your assigned classes.", 0, 230, 260, 900, 50);
        }
        else
        {
            int sid = database.getStudentIdForUser(currentUser.userId);
            vector<AttendanceRecord> ar = database.getStudentAttendance(sid);
            vector<MarkRecord> mr = database.getMarksForStudent(sid);
            ctl(h, "STATIC", ("ATTENDANCE ENTRIES   " + num((int)ar.size()) + "       MARKS ENTRIES   " + num((int)mr.size())).c_str(), 0, 230, 195, 900, 45);
            ctl(h, "STATIC", "Your attendance history and recorded academic results are available in the navigation.", 0, 230, 260, 900, 50);
        }
    }
    if (currentUser.role == "admin" && p == 1)
    {
        ctl(h, "STATIC", "Create student or teacher", 0, 230, 140, 400, 25);
        ctl(h, "STATIC", "Full name", 0, 230, 175, 160, 22);
        nameEdit = ctl(h, "EDIT", "", WS_BORDER, 230, 200, 190, 30, ID_NAME);
        ctl(h, "STATIC", "Username", 0, 440, 175, 160, 22);
        userEdit = ctl(h, "EDIT", "", WS_BORDER, 440, 200, 190, 30, ID_USER);
        ctl(h, "STATIC", "Password (8+ chars)", 0, 650, 175, 180, 22);
        passEdit = ctl(h, "EDIT", "", WS_BORDER | ES_PASSWORD, 650, 200, 190, 30, ID_PASS);
        ctl(h, "STATIC", "Role", 0, 860, 175, 80, 22);
        roleCombo = ctl(h, "COMBOBOX", "", CBS_DROPDOWNLIST, 860, 200, 130, 120, ID_ROLE);
        SendMessageA(roleCombo, CB_ADDSTRING, 0, (LPARAM) "Student");
        SendMessageA(roleCombo, CB_ADDSTRING, 0, (LPARAM) "Teacher");
        SendMessageA(roleCombo, CB_SETCURSEL, 0, 0);
        ctl(h, "STATIC", "Class ID (student only)", 0, 230, 245, 190, 22);
        classEdit = ctl(h, "EDIT", "", WS_BORDER, 230, 270, 190, 30, ID_CLASS);
        ctl(h, "BUTTON", "CREATE ACCOUNT", BS_PUSHBUTTON, 440, 268, 180, 34, ID_ACTION_BASE);
        ctl(h, "STATIC", "Student ID", 0, 650, 245, 120, 22);
        studentEdit = ctl(h, "EDIT", "", WS_BORDER, 650, 270, 130, 30, ID_STUDENT);
        ctl(h, "STATIC", "Move to class ID", 0, 800, 245, 140, 22);
        ctl(h, "EDIT", "", WS_BORDER, 800, 270, 130, 30, ID_CLASS + 100);
        ctl(h, "BUTTON", "MOVE STUDENT", BS_PUSHBUTTON, 950, 268, 170, 34, ID_ACTION_BASE + 1);
        ctl(h, "STATIC", "Active student directory (Student ID | Name | Username | Current class)", 0, 230, 330, 900, 25);
        listBox = ctl(h, "LISTBOX", "", WS_BORDER | LBS_NOTIFY | WS_VSCROLL, 230, 360, 900, 290, ID_LIST);
        refreshList();
    }
    if (currentUser.role == "admin" && p == 2)
    {
        ctl(h, "STATIC", "Teacher ID", 0, 230, 150, 130, 22);
        userEdit = ctl(h, "EDIT", "", WS_BORDER, 230, 175, 150, 30, ID_USER);
        ctl(h, "STATIC", "Class ID", 0, 400, 150, 130, 22);
        classEdit = ctl(h, "EDIT", "", WS_BORDER, 400, 175, 150, 30, ID_CLASS);
        ctl(h, "BUTTON", "ASSIGN CLASS TO TEACHER", BS_PUSHBUTTON, 570, 173, 240, 34, ID_ACTION_BASE + 2);
        ctl(h, "STATIC", "Deactivate user ID", 0, 830, 150, 150, 22);
        studentEdit = ctl(h, "EDIT", "", WS_BORDER, 830, 175, 130, 30, ID_STUDENT);
        ctl(h, "BUTTON", "DEACTIVATE", BS_PUSHBUTTON, 970, 173, 150, 34, ID_ACTION_BASE + 3);
        listBox = ctl(h, "LISTBOX", "", WS_BORDER | WS_VSCROLL, 230, 250, 900, 390, ID_LIST);
        refreshList();
    }
    if (currentUser.role == "admin" && p == 3)
    {
        ctl(h, "STATIC", "New class name", 0, 230, 155, 180, 22);
        nameEdit = ctl(h, "EDIT", "", WS_BORDER, 230, 180, 260, 32, ID_NAME);
        ctl(h, "BUTTON", "ADD CLASS", BS_PUSHBUTTON, 510, 178, 150, 36, ID_ACTION_BASE + 4);
        listBox = ctl(h, "LISTBOX", "", WS_BORDER | WS_VSCROLL, 230, 250, 850, 390, ID_LIST);
        refreshList();
    }
    if ((currentUser.role == "admin" && p == 4) || (currentUser.role == "teacher" && p == 3) || (currentUser.role == "student" && p == 1))
    {
        if (currentUser.role == "teacher")
        {
            ctl(h, "STATIC", "Student ID", 0, 230, 145, 130, 22);
            studentEdit = ctl(h, "EDIT", "", WS_BORDER, 230, 170, 130, 30, ID_STUDENT);
            ctl(h, "STATIC", "Date (YYYY-MM-DD)", 0, 380, 145, 180, 22);
            dateEdit = ctl(h, "EDIT", "", WS_BORDER, 380, 170, 160, 30, ID_DATE);
            statusCombo = ctl(h, "COMBOBOX", "", CBS_DROPDOWNLIST, 560, 170, 140, 120, ID_STATUS);
            SendMessageA(statusCombo, CB_ADDSTRING, 0, (LPARAM) "Present");
            SendMessageA(statusCombo, CB_ADDSTRING, 0, (LPARAM) "Absent");
            SendMessageA(statusCombo, CB_SETCURSEL, 0, 0);
            ctl(h, "BUTTON", "SAVE ATTENDANCE", BS_PUSHBUTTON, 720, 168, 190, 36, ID_ACTION_BASE + 5);
        }
        listBox = ctl(h, "LISTBOX", "", WS_BORDER | WS_VSCROLL, 230, currentUser.role == "teacher" ? 245 : 155, 900, 420, ID_LIST);
        refreshList();
    }
    if ((currentUser.role == "admin" && p == 5) || (currentUser.role == "teacher" && p == 4) || (currentUser.role == "student" && p == 2))
    {
        if (currentUser.role == "teacher")
        {
            ctl(h, "STATIC", "Student ID", 0, 230, 145, 130, 22);
            studentEdit = ctl(h, "EDIT", "", WS_BORDER, 230, 170, 120, 30, ID_STUDENT);
            ctl(h, "STATIC", "Title", 0, 370, 145, 120, 22);
            markTitleEdit = ctl(h, "EDIT", "", WS_BORDER, 370, 170, 190, 30, ID_MARKTITLE);
            ctl(h, "STATIC", "Marks", 0, 580, 145, 80, 22);
            markValueEdit = ctl(h, "EDIT", "", WS_BORDER, 580, 170, 90, 30, ID_MARKS);
            ctl(h, "STATIC", "Total", 0, 690, 145, 80, 22);
            markTotalEdit = ctl(h, "EDIT", "", WS_BORDER, 690, 170, 90, 30, ID_TOTAL);
            statusCombo = ctl(h, "COMBOBOX", "", CBS_DROPDOWNLIST, 800, 170, 140, 100, ID_STATUS);
            SendMessageA(statusCombo, CB_ADDSTRING, 0, (LPARAM) "Assignment");
            SendMessageA(statusCombo, CB_ADDSTRING, 0, (LPARAM) "Exam");
            SendMessageA(statusCombo, CB_SETCURSEL, 0, 0);
            ctl(h, "BUTTON", "SAVE MARKS", BS_PUSHBUTTON, 960, 168, 160, 36, ID_ACTION_BASE + 6);
        }
        listBox = ctl(h, "LISTBOX", "", WS_BORDER | WS_VSCROLL, 230, currentUser.role == "teacher" ? 245 : 155, 900, 420, ID_LIST);
        refreshList();
    }
    if (currentUser.role == "admin" && p == 6)
    {
        ctl(h, "STATIC", "Live summary", 0, 230, 150, 500, 30);
        string report = "Students: " + num(database.getCount("students")) + "    Teachers: " + num(database.getCount("teachers")) + "    Classes: " + num(database.getCount("classes")) + "    Attendance today: " + num(database.getCount("attendance"));
        ctl(h, "STATIC", report.c_str(), 0, 230, 200, 900, 45);
        ctl(h, "STATIC", "Use Attendance Oversight and Marks & Assessments to review the latest records.", 0, 230, 270, 900, 35);
    }

    InvalidateRect(h, NULL, TRUE);
    UpdateWindow(h);
}
void Application::refreshList()
{
    if (!listBox)
        return;
    SendMessageA(listBox, LB_RESETCONTENT, 0, 0);
    ostringstream out;
    if (currentUser.role == "admin" && page == 1)
    {
        vector<StudentRecord> v = database.getStudents();
        for (size_t i = 0; i < v.size(); i++)
        {
            out.str("");
            out << "ID " << v[i].studentId << " | User ID " << v[i].userId << " | " << v[i].fullName << " | " << v[i].username << " | " << v[i].className;
            SendMessageA(listBox, LB_ADDSTRING, 0, (LPARAM)out.str().c_str());
        }
    }
    else if (currentUser.role == "admin" && page == 2)
    {
        vector<UserRecord> v = database.getUsers("teacher");
        for (size_t i = 0; i < v.size(); i++)
        {
            out.str("");
            out << "User ID " << v[i].userId << " | " << v[i].fullName << " | " << v[i].username;
            SendMessageA(listBox, LB_ADDSTRING, 0, (LPARAM)out.str().c_str());
        }
        vector<ClassRecord> cs = database.getClasses();
        for (size_t i = 0; i < cs.size(); i++)
        {
            out.str("");
            out << "Class ID " << cs[i].classId << " | " << cs[i].className;
            SendMessageA(listBox, LB_ADDSTRING, 0, (LPARAM)out.str().c_str());
        }
    }
    else if (currentUser.role == "admin" && page == 3)
    {
        vector<ClassRecord> v = database.getClasses();
        for (size_t i = 0; i < v.size(); i++)
        {
            out.str("");
            out << "Class ID " << v[i].classId << " | " << v[i].className;
            SendMessageA(listBox, LB_ADDSTRING, 0, (LPARAM)out.str().c_str());
        }
    }
    else if ((currentUser.role == "admin" && page == 4) || (currentUser.role == "teacher" && page == 3) || (currentUser.role == "student" && page == 1))
    {
        vector<AttendanceRecord> v;
        if (currentUser.role == "student")
            v = database.getStudentAttendance(database.getStudentIdForUser(currentUser.userId));
        else if (currentUser.role == "teacher")
            v = database.getTeacherAttendance(currentUser.userId);
        else
            v = database.getAllAttendance();
        for (size_t i = 0; i < v.size(); i++)
        {
            out.str("");
            out << v[i].attendanceDate << " | " << v[i].studentName << " | " << v[i].status;
            SendMessageA(listBox, LB_ADDSTRING, 0, (LPARAM)out.str().c_str());
        }
    }
    else if ((currentUser.role == "admin" && page == 5) || (currentUser.role == "teacher" && page == 4) || (currentUser.role == "student" && page == 2))
    {
        vector<MarkRecord> v;

        if (currentUser.role == "student")
        {
            v = database.getMarksForStudent(
                database.getStudentIdForUser(currentUser.userId));
        }
        else if (currentUser.role == "teacher")
        {
            v = database.getMarksForTeacher(currentUser.userId);
        }
        else
        {
            v = database.getAllMarks();
        }

        for (size_t i = 0; i < v.size(); i++)
        {
            out.str("");
            out << v[i].studentName << " | " << v[i].className << " | " << v[i].assessment << " | " << v[i].marks << "/" << v[i].total << " | " << v[i].date;
            SendMessageA(listBox, LB_ADDSTRING, 0, (LPARAM)out.str().c_str());
        }
    }
    else if (currentUser.role == "teacher" && (page == 1 || page == 2))
    {
        vector<ClassRecord> v = database.getTeacherClasses(currentUser.userId);
        for (size_t i = 0; i < v.size(); i++)
        {
            out.str("");
            out << "Class ID " << v[i].classId << " | " << v[i].className;
            SendMessageA(listBox, LB_ADDSTRING, 0, (LPARAM)out.str().c_str());
        }
        if (page == 2)
        {
            vector<StudentRecord> st = database.getStudentsForTeacher(currentUser.userId);
            for (size_t i = 0; i < st.size(); i++)
            {
                out.str("");
                out << "Student ID " << st[i].studentId << " | " << st[i].fullName << " | " << st[i].className;
                SendMessageA(listBox, LB_ADDSTRING, 0, (LPARAM)out.str().c_str());
            }
        }
    }
}
void Application::handleAction(int a)
{
    if (a == 0)
        createAccount();
    else if (a == 1)
        moveStudent();
    else if (a == 2)
        assignClass();
    else if (a == 3)
        deactivateUser();
    else if (a == 4)
        addClass();
    else if (a == 5)
        attendance();
    else if (a == 6)
        saveMark();
}
static string getText(HWND h)
{
    char b[512] = {};
    if (h)
        GetWindowTextA(h, b, 511);
    return b;
}
void Application::createAccount()
{
    string n = getText(nameEdit), u = getText(userEdit), p = getText(passEdit), c = getText(classEdit);
    int role = (int)SendMessageA(roleCombo, CB_GETCURSEL, 0, 0);
    const char *r = role == 0 ? "student" : "teacher";
    int id = 0;
    if (!database.registerUser(u.c_str(), p.c_str(), r, n.c_str(), id))
    {
        MessageBoxA(dashboardWindow, "Could not create account. Check all fields, password length and username uniqueness.", "Account", MB_ICONWARNING);
        return;
    }
    if (role == 0)
    {
        int cid = atoi(c.c_str());
        if (cid <= 0 || !database.addStudent(id, cid))
        {
            database.setUserActive(id, false);
            MessageBoxA(dashboardWindow, "Student account was not linked. Verify the class ID; the account has been deactivated.", "Account", MB_ICONERROR);
            return;
        }
    }
    MessageBoxA(dashboardWindow, "Account created successfully.", "Attendance Manager", MB_ICONINFORMATION);
    showPage(1);
}
void Application::moveStudent()
{
    int sid = atoi(getText(studentEdit).c_str());
    HWND e = GetDlgItem(dashboardWindow, ID_CLASS + 100);
    int cid = atoi(getText(e).c_str());
    if (sid <= 0 || cid <= 0 || !database.moveStudent(sid, cid))
    {
        MessageBoxA(dashboardWindow, "Could not move student. Check Student ID and Class ID.", "Move student", MB_ICONWARNING);
        return;
    }
    MessageBoxA(dashboardWindow, "Student moved. Existing attendance and marks remain in the database history.", "Success", MB_ICONINFORMATION);
    showPage(1);
}
void Application::assignClass()
{
    int tid = atoi(getText(userEdit).c_str()), cid = atoi(getText(classEdit).c_str());
    if (tid <= 0 || cid <= 0 || !database.assignTeacherClass(tid, cid))
    {
        MessageBoxA(dashboardWindow, "Assignment failed. Verify the teacher ID and class ID.", "Assign class", MB_ICONWARNING);
        return;
    }
    MessageBoxA(dashboardWindow, "Class assigned to teacher.", "Success", MB_ICONINFORMATION);
    showPage(2);
}
void Application::deactivateUser()
{
    int id = atoi(getText(studentEdit).c_str());
    if (id <= 0 || !database.removeUser(id))
    {
        MessageBoxA(dashboardWindow, "Could not deactivate user. Admin accounts cannot be removed.", "Deactivate", MB_ICONWARNING);
        return;
    }
    MessageBoxA(dashboardWindow, "Account deactivated. Historical attendance and marks are preserved.", "Success", MB_ICONINFORMATION);
    showPage(2);
}
void Application::addClass()
{
    string n = getText(nameEdit);
    if (!database.addClass(n))
    {
        MessageBoxA(dashboardWindow, "Could not add class. Name may be empty or already exists.", "Add class", MB_ICONWARNING);
        return;
    }
    showPage(3);
}
void Application::attendance()
{
    int sid = atoi(getText(studentEdit).c_str());
    string d = getText(dateEdit);
    int sel = (int)SendMessageA(statusCombo, CB_GETCURSEL, 0, 0);
    const char *st = sel == 0 ? "Present" : "Absent";
    if (sid <= 0 || d.size() != 10 || !database.markAttendance(sid, currentUser.userId, d, st))
    {
        MessageBoxA(dashboardWindow, "Attendance was not saved. Confirm the student belongs to one of your assigned classes and use YYYY-MM-DD.", "Attendance", MB_ICONWARNING);
        return;
    }
    MessageBoxA(dashboardWindow, "Attendance saved.", "Success", MB_ICONINFORMATION);
    showPage(3);
}
void Application::saveMark()
{
    int sid = atoi(getText(studentEdit).c_str());
    string title = getText(markTitleEdit);
    double m = atof(getText(markValueEdit).c_str()), t = atof(getText(markTotalEdit).c_str());
    int sel = (int)SendMessageA(statusCombo, CB_GETCURSEL, 0, 0);
    const char *type = sel == 0 ? "Assignment" : "Exam";
    if (sid <= 0 || !database.saveMark(sid, currentUser.userId, type, m, t, title))
    {
        MessageBoxA(dashboardWindow, "Marks not saved. Verify student is in your assigned class and marks are within the total.", "Marks", MB_ICONWARNING);
        return;
    }
    MessageBoxA(dashboardWindow, "Marks saved successfully.", "Success", MB_ICONINFORMATION);
    showPage(4);
}
void Application::logout()
{
    if (dashboardWindow)
    {
        DestroyWindow(dashboardWindow);
        dashboardWindow = nullptr;
    }
    SetWindowTextA(passwordEdit, "");
    ShowWindow(loginWindow, SW_SHOW);
}