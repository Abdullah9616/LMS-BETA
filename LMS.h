#pragma once
#ifndef LMS_H
#define LMS_H

#include "Admin.h"

class LMS {
public:
    vector<Course*> allCourses;
    Admin* admin;

    LMS();
    void loadAllData();
    void start();
};

#endif

