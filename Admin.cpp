#include "Admin.h"
#include "Student.h"
#include "Teacher.h"
#include "Course.h"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;


Admin::Admin(string e, string pass, string n, string id)
    : user(e, pass, n, id) {
}

//Login
void Admin::login() {
    string email, pw;
again:
    cout << "Enter Email: ";
    cin >> email;
    cout << "Enter Password: ";
    cin >> pw;

    if (email == Email && pw == Password)
        cout << "LOGIN SUCCESS\n";
    else {
        cout << "Login Failed!\n";
        goto again;
    }
}

// Write students to file
void Admin::saveStudentsToFile() {
    ofstream out("students.txt", ios::trunc);
    for (auto s : allStudents) {
        out << s->getName() << "|"
            << s->getID() << "|"
            << s->getEmail() << "|"
            << s->getPassword() << "\n";
    }
}
//Write teachers ro file
void Admin::saveTeachersToFile() {
    ofstream out("teachers.txt", ios::trunc);
    for (auto t : allTeachers) {
        out << t->getName() << "|"
            << t->getID() << "|"
            << t->getEmail() << "|"
            << t->getPassword() << "|"
            << (t->myCourse ? t->myCourse->courseName : "NONE")
            << "\n";
    }
}

// Load students to program
void Admin::loadStudents(vector<Course*>& courses) {
    allStudents.clear();
    ifstream in("students.txt");
    if (!in.is_open()) return;

    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        string name, id, email, pass;
        getline(ss, name, '|');
        getline(ss, id, '|');
        getline(ss, email, '|');
        getline(ss, pass, '|');

        if (name.empty()) continue;

        Student* s = new Student(name, id, email, pass);
        allStudents.push_back(s);
    }
}
//Load teachers to program
void Admin::loadTeachers(vector<Course*>& courses) {
    allTeachers.clear();
    ifstream in("teachers.txt");
    if (!in.is_open()) return;

    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        string name, id, email, pass, cname;
        getline(ss, name, '|');
        getline(ss, id, '|');
        getline(ss, email, '|');
        getline(ss, pass, '|');
        getline(ss, cname, '|');

        if (name.empty()) continue;

        Course* theCourse = nullptr;
        for (auto c : courses)
            if (c->courseName == cname)
                theCourse = c;

        Teacher* t = new Teacher(email, pass, name, id, theCourse);
        if (theCourse)
            theCourse->assignedTeacher = t;

        allTeachers.push_back(t);
    }
}

//Create student
void Admin::createStudent(vector<Course*>& courses) {
    string n, id, email, pass;
    cout << "Enter Student Name: ";
    cin >> n;
    cout << "Enter Student ID: ";
    cin >> id;
    cout << "Enter Student Email: ";
    cin >> email;
    cout << "Enter Password: ";
    cin >> pass;

    Student* st = new Student(n, id, email, pass);

    cout << "Enroll student into how many courses? ";
    int c;
    cin >> c;

    for (int i = 0; i < c; i++) {
        cout << "\nAvailable Courses:\n";
        for (int j = 0; j < courses.size(); j++)
            cout << j + 1 << ". " << courses[j]->courseName << endl;

        int ch;
        cout << "Choose Course: ";
        cin >> ch;

        if (ch >= 1 && ch <= courses.size())
            courses[ch - 1]->enrolledStudents.push_back(st);
    }

    allStudents.push_back(st);
    saveStudentsToFile();
    cout << "Student Created Successfully!\n";
}

//CREATE TEACHER
void Admin::createTeacher(vector<Course*>& courses) {
    string n, id, email, pass;
    cout << "Enter Teacher Name: ";
    cin >> n;
    cout << "Enter Teacher ID: ";
    cin >> id;
    cout << "Enter Teacher Email: ";
    cin >> email;
    cout << "Enter Password: ";
    cin >> pass;

    cout << "Assign a course to teacher:\n";
    for (int i = 0; i < courses.size(); i++)
        cout << i + 1 << ". " << courses[i]->courseName << endl;

    int ch;
    cout << "Choose Course: ";
    cin >> ch;

    if (ch < 1 || ch > courses.size()) return;

    Teacher* t = new Teacher(email, pass, n, id, courses[ch - 1]);
    courses[ch - 1]->assignedTeacher = t;

    allTeachers.push_back(t);
    saveTeachersToFile();
    cout << "Teacher Created Successfully!\n";
}

//Admin Menu
void Admin::menu(vector<Course*>& courses) {
    int c;
    while (true) {
        cout << "\n************ ADMIN MENU ************\n";
        cout << "1. Create Student\n2. Create Teacher\n3. View Students\n4. View Teachers\n5. Exit\n";
        cout << "Enter choice: ";
        cin >> c;

        switch (c) {
        case 1: createStudent(courses); break;
        case 2: createTeacher(courses); break;
        case 3:
            for (auto s : allStudents)
                cout << s->getName() << " - " << s->getID() << endl;
            break;
        case 4:
            for (auto t : allTeachers)
                cout << t->getName() << " - " << t->getID() << endl;
            break;
        case 5: return;
        default: cout << "Invalid choice!\n";
        }
    }
}
