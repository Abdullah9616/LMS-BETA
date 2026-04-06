#include "Student.h"
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

//Constructor
Student::Student() {}

Student::Student(string n, string id, string e, string pass)
    : user(e, pass, n, id) {
}

//Login function
void Student::login() {
    string email, pw;
up:
    cout << "Enter Email: ";
    cin >> email;
    cout << "Enter Password: ";
    cin >> pw;

    if (email == Email && pw == Password)
        cout << "LOGIN SUCCESS\n";
    else {
        cout << "Login failed\n";
        goto up;
    }
}

//Show Attendance
void Student::showAttendance() {
    cout << "\n--- Attendance Records ---\n";

    for (auto c : enrolledCourses) {
        cout << "\nCourse: " << c->courseName << endl;

        for (auto& rec : c->attendanceList) {
            if (rec.studentName == Name) {
                cout << (rec.status ? "Present" : "Absent") << endl;
            }
        }
    }
}

//Submit Assignment
void Student::submitAssignment() {
    cout << "\nYour Courses:\n";
    for (int i = 0; i < enrolledCourses.size(); i++)
        cout << i + 1 << ". " << enrolledCourses[i]->courseName << endl;

    int c;
    cout << "Select Course: ";
    cin >> c;

    if (c < 1 || c > enrolledCourses.size()) return;

    Course* course = enrolledCourses[c - 1];

    cout << "\nAssignments:\n";
    for (int i = 0; i < course->courseAssignments.size(); i++)
        cout << i + 1 << ". " << course->courseAssignments[i].title << endl;

    int a;
    cout << "Select assignment number: ";
    cin >> a;

    if (a < 1 || a > course->courseAssignments.size()) return;

    string record = Name + " submitted " + course->courseAssignments[a - 1].title;

    course->submissionsPerCourse[course->courseName].push_back(record);

    ofstream out("submissions.txt", ios::app);
    out << course->courseName << "|" << record << "\n";

    cout << "Submission successful!\n";
}

// List Enrolled Students
void Student::Courses() {
    for (auto c : enrolledCourses)
        cout << c->courseName << endl;
}

//Student Munu
void Student::menu() {
    int choice;
    while (true) {
        cout << "\n************ STUDENT MENU ************\n";
        cout << "1. Check Attendance\n";
        cout << "2. Submit Assignment\n";
        cout << "3. Enrolled Courses\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: showAttendance(); break;
        case 2: submitAssignment(); break;
        case 3: Courses(); break;
        case 4: return;
        default: cout << "Invalid choice!\n";
        }
    }
}
