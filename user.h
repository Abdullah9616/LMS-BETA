#pragma once
#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

class user {
protected:
    string Name;
    string ID;
    string Email;
    string Password;

public:
    user();
    user(string e, string p, string n, string id);

    string getName();
    string getID();
    string getEmail();
    string getPassword();

    virtual void login() = 0;
};

#endif
