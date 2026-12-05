
#include "../include/Student.h"

Student::Student(int id, string username, string fullName, int classID)
    : User(id, username, fullName, "student")
{
    classId = classID;
}

int Student::getClassId() const
{
    return classId;
}

