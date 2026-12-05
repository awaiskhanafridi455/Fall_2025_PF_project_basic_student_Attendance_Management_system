
#include "../include/User.h"

User::User(int id, string uname, string name, string userRole)
{
    userId = id;
    username = uname;
    fullName = name;
    role = userRole;
}

int User::getUserId() const
{
    return userId;
}

string User::getUsername() const
{
    return username;
}

string User::getFullName() const
{
    return fullName;
}

string User::getRole() const
{
    return role;
}

