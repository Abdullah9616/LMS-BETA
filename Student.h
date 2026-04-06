#pragma once
#ifndef STUDENT_H
#define STUDENT_H

#include "user.h"
#include "Course.h"
#include <vector>

class Student : public user {
public:
    vector<Course*> enrolledCourses;
    vector<string> sGrades;

    Student();
    Student(string n, string id, string e, string pass);

    void login();
    void showAttendance();
    void submitAssignment();
    void Courses();
    void menu();
};

#endif
