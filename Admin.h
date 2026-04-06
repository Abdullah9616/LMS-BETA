#pragma once
#ifndef ADMIN_H
#define ADMIN_H

#include "Student.h"
#include "Teacher.h"
#include <vector>

class Admin : public user {
public:
    vector<Student*> allStudents;
    vector<Teacher*> allTeachers;

    Admin(string e = "", string pass = "", string n = "", string id = "");

    void login();

    // save
    void saveStudentsToFile();
    void saveTeachersToFile();
    void saveAssignmentsToFile(vector<Course*>&);
    void saveAttendanceToFile(vector<Course*>&);
    void saveSubmissionsToFile(vector<Course*>&);
    void saveEnrollmentsToFile(vector<Course*>&);

    // load
    void loadStudents(vector<Course*>&);
    void loadTeachers(vector<Course*>&);
    void loadAssignments(vector<Course*>&);
    void loadAttendance(vector<Course*>&);
    void loadSubmissions(vector<Course*>&);
    void loadEnrollments(vector<Course*>&);

    void createStudent(vector<Course*>&);
    void createTeacher(vector<Course*>&);
    void menu(vector<Course*>&);
};

#endif

