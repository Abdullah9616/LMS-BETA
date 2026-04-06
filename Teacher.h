#pragma once
#ifndef TEACHER_H
#define TEACHER_H

#include "user.h"
#include "Course.h"

class Teacher : public user {
public:
    Course* myCourse;

    Teacher();
    Teacher(string e, string pass, string n, string id, Course* c);

    void login();
    void stdList();
    void markAttendance();
    void uploadAss();
    void checkSubmissions();
    void menu();
};
class Student; 
class Course;  


#endif

