#include "UserManager.h"

bool UserManager::registerUser(const string& uname, const string& pwd, bool admin) {
    if (users.count(uname)) throw LoginException("Username already exists!");
    users[uname] = {pwd, admin};
    return true;
}

bool UserManager::authenticate(const string& uname, const string& pwd) {
    if (!users.count(uname) || users[uname].first != pwd) throw LoginException("Invalid credentials!");
    return users[uname].second;
}

vector<string> UserManager::getAllUsernames() const {
    vector<string> names;
    for (const auto& u : users)
        names.push_back(u.first + (u.second.second ? " (Admin)" : ""));
    return names;
}

bool UserManager::deleteUser(const string& uname) { return users.erase(uname) > 0; }