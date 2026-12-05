
#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"

class Student : public User
{
private:
    int classId;

public:
    Student(int id, string username, string fullName, int classID);

    int getClassId() const;
};

#endif

