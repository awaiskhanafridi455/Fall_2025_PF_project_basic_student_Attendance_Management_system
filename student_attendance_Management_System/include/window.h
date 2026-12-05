#ifndef WINDOW_H
#define WINDOW_H
#include <windows.h>
#include "Database.h"
class Application {
 Database database; HWND loginWindow, dashboardWindow, usernameEdit, passwordEdit, fullNameEdit;
 HWND nameEdit, userEdit, passEdit, roleCombo, classEdit, studentEdit, dateEdit, statusCombo, markTitleEdit, markValueEdit, markTotalEdit, listBox;
 bool setupMode; UserRecord currentUser; int page;
 static LRESULT CALLBACK LoginProc(HWND,UINT,WPARAM,LPARAM);
 static LRESULT CALLBACK DashboardProc(HWND,UINT,WPARAM,LPARAM);
 bool registerWindowClasses(HINSTANCE); void createLoginControls(HWND); void createDashboardControls(HWND);
 void createInitialAdmin(); void login(); void openDashboard(); void logout(); void showPage(int); void handleAction(int);
 void refreshList(); void createAccount(); void addClass(); void moveStudent(); void assignClass(); void deactivateUser(); void attendance(); void saveMark();
public: Application(); int run(HINSTANCE,int);
};
#endif
