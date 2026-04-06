#pragma once
#ifndef ATTENDANCE_H
#define ATTENDANCE_H

#include <string>
using namespace std;

class AttendanceRecord {
public:
    string studentName;
    string courseName;
    bool status;

    AttendanceRecord(string n = "", string c = "", bool s = false);
};

#endif

