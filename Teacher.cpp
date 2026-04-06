#include "Teacher.h"
#include "Student.h"   // include full Student class
#include "Course.h"
#include <iostream>
#include <fstream>
using namespace std;

// Constructor
Teacher::Teacher() : myCourse(nullptr) {}

Teacher::Teacher(string e, string pass, string n, string id, Course* c)
    : user(e, pass, n, id), myCourse(c) {
}

//Login Fuction
void Teacher::login() {
    string email, pw;
re:
    cout << "Enter Email: ";
    cin >> email;
    cout << "Enter Password: ";
    cin >> pw;

    if (email == Email && pw == Password)
        cout << "LOGIN SUCCESS\n";
    else {
        cout << "Login failed\n";
        goto re;
    }
}

//Student List
void Teacher::stdList() {
    cout << "\n--- Student List ---\n";
    for (auto s : myCourse->enrolledStudents)
        cout << s->getName() << endl;
}

//To Mark Attendance
void Teacher::markAttendance() {
    bool status;

    for (auto s : myCourse->enrolledStudents) {
        cout << "Attendance for " << s->getName() << " (1/0): ";
        cin >> status;

        myCourse->attendanceList.push_back(AttendanceRecord(s->getName(), myCourse->courseName, status));

        // Append to file
        ofstream out("attendance.txt", ios::app);
        out << s->getName() << "|" << myCourse->courseName << "|" << status << "\n";
    }
}

//Assignment Upload
void Teacher::uploadAss() {
    string title;
    cout << "Enter Assignment Title: ";
    cin.ignore();
    getline(cin, title);

    myCourse->courseAssignments.push_back(Assignment(title));

    ofstream out("assignments.txt", ios::app);
    out << myCourse->courseName << "|" << title << "\n";

    cout << "Assignment uploaded!\n";
}

//Submissions
void Teacher::checkSubmissions() {
    cout << "\n--- Submissions ---\n";

    for (auto& s : myCourse->submissionsPerCourse[myCourse->courseName])
        cout << s << endl;
}

//Menu
void Teacher::menu() {
    int c;
    while (true) {
        cout << "\n************ TEACHER MENU ************\n";
        cout << "1. Student List\n";
        cout << "2. Mark Attendance\n";
        cout << "3. Upload Assignment\n";
        cout << "4. Check Submissions\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> c;

        switch (c) {
        case 1: stdList(); break;
        case 2: markAttendance(); break;
        case 3: uploadAss(); break;
        case 4: checkSubmissions(); break;
        case 5: return;
        default: cout << "Invalid choice!\n";
        }
    }
}
