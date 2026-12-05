
#ifndef TEACHER_H
#define TEACHER_H

#include "User.h"

class Teacher : public User
{
public:
    Teacher(int id, string username, string fullName);
};

#endif

