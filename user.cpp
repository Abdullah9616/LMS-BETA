#include "user.h"

user::user() {}

user::user(string e, string p, string n, string id)
    : Email(e), Password(p), Name(n), ID(id) {
}

string user::getName() { return Name; }
string user::getID() { return ID; }
string user::getEmail() { return Email; }
string user::getPassword() { return Password; }
