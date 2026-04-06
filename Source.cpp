#include<iostream>
#include<vector>
#include<string>
#include<fstream>
#include<sstream>
#include<map>
using namespace std;

// ================================================
//                BASE USER CLASS
// ================================================
class user {
protected:
    string Name;
    string ID;
    string Email;
    string Password;

public:
    user() {}
    user(string e, string p, string n, string id)
        : Email(e), Password(p), Name(n), ID(id) {
    }

    string getName() { return Name; }
    string getID() { return ID; }
    string getEmail() { return Email; }
    string getPassword() { return Password; }

    virtual void login() = 0;
};

// ================================================
//                ASSIGNMENT CLASS
// ================================================
class Assignment {
public:
    string title;
    Assignment(string t = "") : title(t) {}
};

// ================================================
//            ATTENDANCE RECORD CLASS
// ================================================
class AttendanceRecord {
public:
    string studentName;
    string courseName;
    bool status;

    AttendanceRecord(string n = "", string c = "", bool s = false)
        : studentName(n), courseName(c), status(s) {
    }
};

// Forward declarations
class Student;
class Teacher;

// ================================================
//                  COURSE CLASS
// ================================================
class Course {
public:
    string courseName;
    Teacher* assignedTeacher;
    vector<Student*> enrolledStudents;
    vector<Assignment> courseAssignments;
    vector<AttendanceRecord> attendanceList;

    map<string, vector<string>> submissionsPerCourse;

    Course(string name = "") : courseName(name) {}
};

// ================================================
//                STUDENT CLASS
// ================================================
class Student : public user {
public:
    vector<Course*> enrolledCourses;
    Student() :user("", "", "", "") {}
    Student(string n, string id, string e, string pass)
        : user(e, pass, n, id) {
    }

    void login() {
        string email, pw;
        int count = 0;
        while (count <= 3) {
            cout << "Enter Email: ";
            cin >> email;
            cout << "Enter Password: ";
            cin >> pw;

            if (email == Email && pw == Password) {
                cout << "LOGIN SUCCESS\n";
                break;
            }
            else
            {
                cout << "Login failed\n";
                count++;
            }
        }
    }

    void showAttendance();
    void submitAssignment();

    void Courses() {
        for (auto c : enrolledCourses)
            cout << c->courseName << endl;
    }

    void menu();
};

// ================================================
//                TEACHER CLASS
// ================================================
class Teacher : public user {
public:
    Course* myCourse;

    Teacher() {}
    Teacher(string e, string pass, string n, string id, Course* c)
        : user(e, pass, n, id), myCourse(c) {
    }

    void login() {
        string email, pw;
    re:
        cout << "Enter Email: ";
        cin >> email;
        cout << "Enter Password: ";
        cin >> pw;

        if (email == Email && pw == Password)
            cout << "LOGIN SUCCESS\n";
        else
        {
            cout << "Login failed\n";
            goto re;
        }
    }

    void stdList();
    void markAttendance();
    void uploadAss();
    void checkSubmissions();

    void menu();
};
// ==========================================================
//                     ADMIN CLASS
// ==========================================================
class Admin : public user {
public:
    vector<Student*> allStudents;
    vector<Teacher*> allTeachers;

    Admin(string e = "", string pass = "", string n = "", string id = "")
        : user(e, pass, n, id) {
    }

    void login() {
        string email, pw;
    again:
        cout << "Enter Email: ";
        cin >> email;
        cout << "Enter Password: ";
        cin >> pw;

        if (email == Email && pw == Password)
            cout << "LOGIN SUCCESS\n";
        else
        {
            cout << "Login Failed!\n";
            goto again;
        }
    }

    // ======================================================
    //                   SAVE FUNCTIONS
    // ======================================================

    void saveStudentsToFile() {
        ofstream out("students.txt", ios::trunc);
        for (auto s : allStudents) {
            out << s->getName() << "|"
                << s->getID() << "|"
                << s->getEmail() << "|"
                << s->getPassword() << "\n";
        }
    }

    void saveTeachersToFile() {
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

    void saveAssignmentsToFile(vector<Course*>& courses) {
        ofstream out("assignments.txt", ios::trunc);
        for (auto c : courses) {
            for (auto& a : c->courseAssignments) {
                out << c->courseName << "|" << a.title << "\n";
            }
        }
    }

    void saveAttendanceToFile(vector<Course*>& courses) {
        ofstream out("attendance.txt", ios::trunc);
        for (auto c : courses) {
            for (auto& rec : c->attendanceList) {
                out << rec.studentName << "|"
                    << c->courseName << "|"
                    << rec.status << "\n";
            }
        }
    }

    void saveSubmissionsToFile(vector<Course*>& courses) {
        ofstream out("submissions.txt", ios::trunc);
        for (auto c : courses) {
            for (auto& sub : c->submissionsPerCourse[c->courseName]) {
                out << c->courseName << "|" << sub << "\n";
            }
        }
    }

    void saveEnrollmentsToFile(vector<Course*>& courses) {
        ofstream out("enrollments.txt", ios::trunc);
        for (auto c : courses) {
            for (auto s : c->enrolledStudents) {
                out << s->getName() << "|" << c->courseName << "\n";
            }
        }
    }


    // ======================================================
    //                   LOAD FUNCTIONS
    // ======================================================

    void loadStudents(vector<Course*>& courses) {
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

    void loadTeachers(vector<Course*>& courses) {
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
            theCourse->assignedTeacher = t;

            allTeachers.push_back(t);
        }
    }

    void loadAssignments(vector<Course*>& courses) {
        ifstream in("assignments.txt");
        if (!in.is_open()) return;


        for (auto c : courses)
            c->courseAssignments.clear();

        string line;
        while (getline(in, line)) {
            stringstream ss(line);
            string cname, title;

            getline(ss, cname, '|');
            getline(ss, title, '|');

            for (auto c : courses) {
                if (c->courseName == cname)
                    c->courseAssignments.push_back(Assignment(title));
            }
        }
    }

    void loadAttendance(vector<Course*>& courses) {
        ifstream in("attendance.txt");
        if (!in.is_open()) return;

        for (auto c : courses)
            c->attendanceList.clear();

        string line;
        while (getline(in, line)) {
            stringstream ss(line);
            string student, cname, statusStr;

            getline(ss, student, '|');
            getline(ss, cname, '|');
            getline(ss, statusStr, '|');

            bool status = (statusStr == "1");

            for (auto c : courses)
                if (c->courseName == cname)
                    c->attendanceList.push_back(AttendanceRecord(student, cname, status));
        }
    }

    void loadSubmissions(vector<Course*>& courses) {
        ifstream in("submissions.txt");
        if (!in.is_open()) return;

        for (auto c : courses)
            c->submissionsPerCourse[c->courseName].clear();

        string line;
        while (getline(in, line)) {
            stringstream ss(line);
            string cname, record;

            getline(ss, cname, '|');
            getline(ss, record, '|');

            for (auto c : courses) {
                if (c->courseName == cname)
                    c->submissionsPerCourse[c->courseName].push_back(record);
            }
        }
    }

    void loadEnrollments(vector<Course*>& courses) {
        ifstream in("enrollments.txt");
        if (!in.is_open()) return;

        string line;
        while (getline(in, line)) {
            stringstream ss(line);
            string name, cname;

            getline(ss, name, '|');
            getline(ss, cname, '|');


            Student* stu = nullptr;
            for (auto s : allStudents)
                if (s->getName() == name)
                    stu = s;


            Course* course = nullptr;
            for (auto c : courses)
                if (c->courseName == cname)
                    course = c;

            if (stu && course)
                course->enrolledStudents.push_back(stu);
            stu->enrolledCourses.push_back(course);
        }
    }


    // ==========================================================
    //        CREATE STUDENT 
    // ==========================================================
    void createStudent(vector<Course*>& courses) {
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
        saveEnrollmentsToFile(courses);


        cout << "Student Created Successfully!\n";
    }

    // ==========================================================
    //        CREATE TEACHER (writes immediately to file)
    // ==========================================================
    void createTeacher(vector<Course*>& courses) {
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

    // ==========================================================
    //                       ADMIN MENU
    // ==========================================================
    void menu(vector<Course*>& courses) {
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
};
// =========================================================
//                  STUDENT FUNCTIONS
// =========================================================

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

void Student::menu() {
    int choice;
    while (true) {
        cout << "\n************ STUDENT MENU ************\n";
        cout << "1. Check Attendance\n2. Submit Assignment\n3. Enrolled Courses\n4. Exit\n";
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


// =========================================================
//                  TEACHER FUNCTIONS
// =========================================================

void Teacher::stdList() {
    cout << "\n--- Student List ---\n";
    for (auto s : myCourse->enrolledStudents)
        cout << s->getName() << endl;
}

void Teacher::markAttendance() {
    bool status;

    for (auto s : myCourse->enrolledStudents) {
        cout << "Attendance for " << s->getName() << " (1/0): ";
        cin >> status;

        myCourse->attendanceList.push_back(AttendanceRecord(s->getName(), myCourse->courseName, status));


        ofstream out("attendance.txt", ios::app);
        out << s->getName() << "|" << myCourse->courseName << "|" << status << "\n";
    }
}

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

void Teacher::checkSubmissions() {
    cout << "\n--- Submissions ---\n";

    for (auto& s : myCourse->submissionsPerCourse[myCourse->courseName])
        cout << s << endl;
}

void Teacher::menu() {
    int c;
    while (true) {
        cout << "\n************ TEACHER MENU ************\n";
        cout << "1. Student List\n2. Mark Attendance\n3. Upload Assignment\n4. Check Submissions\n5. Exit\n";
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


// =========================================================
//                     LMS DRIVER CLASS
// =========================================================
class LMS {
public:
    vector<Course*> allCourses;
    Admin* admin;

    LMS() {

        allCourses.push_back(new Course("OOP"));
        allCourses.push_back(new Course("DSA"));
        allCourses.push_back(new Course("Operating Systems"));


        admin = new Admin("admin@gmail.com", "admin123", "MainAdmin", "A01");


        loadAllData();
    }

    void loadAllData() {
        admin->loadStudents(allCourses);
        admin->loadTeachers(allCourses);
        admin->loadAssignments(allCourses);
        admin->loadAttendance(allCourses);
        admin->loadSubmissions(allCourses);
        admin->loadEnrollments(allCourses);

    }

    void start() {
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
};


// =========================================================
//                          MAIN
// =========================================================
int main() {
    LMS system;
    system.start();
    return 0;
}