#ifndef USERMANAGER_H
#define USERMANAGER_H

#include <map>
#include <vector>
#include <string>
#include "Exceptions.h"

using namespace std;

class UserManager {
    map<string, pair<string, bool>> users;

public:
    UserManager() = default;
    ~UserManager() = default;
    bool registerUser(const string& uname, const string& pwd, bool admin = false);
    bool authenticate(const string& uname, const string& pwd);
    vector<string> getAllUsernames() const;
    bool deleteUser(const string& uname);
};
#endif