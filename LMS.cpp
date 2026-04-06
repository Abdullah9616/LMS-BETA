#include "LMS.h"
#include "Student.h"
#include "Teacher.h"
#include "Course.h"
#include <iostream>
using namespace std;

// ==================== Constructor ====================
LMS::LMS() {
    // default courses
    allCourses.push_back(new Course("OOP"));
    allCourses.push_back(new Course("DSA"));
    allCourses.push_back(new Course("Operating Systems"));

    // create admin
    admin = new Admin("admin@gmail.com", "admin123", "MainAdmin", "A01");

    // Load stored data
    loadAllData();
}

// ==================== Load All Data ====================
void LMS::loadAllData() {
    admin->loadStudents(allCourses);
    admin->loadTeachers(allCourses);
    // add other load functions as needed
}

// ==================== Start LMS ====================
void LMS::start() {
    int role;
    cout << "\n========== LMS LOGIN ==========\n";
    cout << "1. Admin\n2. Teacher\n3. Student\nChoose role: ";
    cin >> role;

    switch (role) {
    case 1:
        admin->login();
        admin->menu(allCourses);
        break;

    case 2: {
        string email, pass;
        cout << "Teacher Email: ";
        cin >> email;
        cout << "Password: ";
        cin >> pass;

        for (auto t : admin->allTeachers) {
            if (t->getEmail() == email && t->getPassword() == pass) {
                t->menu();
                return;
            }
        }
        cout << "Teacher Not Found!\n";
        break;
    }

    case 3: {
        string email, pass;
        cout << "Student Email: ";
        cin >> email;
        cout << "Password: ";
        cin >> pass;

        for (auto s : admin->allStudents) {
            if (s->getEmail() == email && s->getPassword() == pass) {
                s->menu();
                return;
            }
        }
        cout << "Student Not Found!\n";
        break;
    }

    default:
        cout << "Invalid Choice!\n";
    }
}
