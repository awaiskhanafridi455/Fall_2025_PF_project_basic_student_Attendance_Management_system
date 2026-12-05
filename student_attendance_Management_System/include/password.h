
#ifndef PASSWORD_H
#define PASSWORD_H

#include <string>
using namespace std;

class Password
{
public:
    static string hashPassword(const string& password);
    static bool verifyPassword(
        const string& password,
        const string& storedHash
    );
};

#endif

