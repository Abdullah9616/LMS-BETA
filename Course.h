#pragma once
#ifndef COURSE_H
#define COURSE_H

#include <vector>
#include <map>
#include <string>
#include "Assignment.h"
#include "AttendanceRecord.h"

using namespace std;

class Student;
class Teacher;

class Course {
public:
    string courseName;
    Teacher* assignedTeacher;
    vector<Student*> enrolledStudents;
    vector<Assignment> courseAssignments;
    vector<AttendanceRecord> attendanceList;
    map<string, vector<string>> submissionsPerCourse;

    Course(string name = "");
};

#endif

