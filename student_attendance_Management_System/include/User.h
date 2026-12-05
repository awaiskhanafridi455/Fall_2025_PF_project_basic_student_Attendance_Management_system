
#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

class User
{
protected:
    int userId;
    string username;
    string fullName;
    string role;

public:
    User(int id, string uname, string name, string userRole);

    int getUserId() const;
    string getUsername() const;
    string getFullName() const;
    string getRole() const;
};

#endif

