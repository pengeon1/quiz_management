#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>

using namespace std;

class UserManager;
class QuizManager;

class User {
protected:
    string username;
    string password;
    bool isAdmin;
public:
    User(const string& uname, const string& pwd, bool admin = false);
    virtual ~User() = default;
    virtual void showMenu() = 0;
    string getUsername() const;
    bool isAdminUser() const;
    friend ostream& operator<<(ostream& os, const User& user);
};

class Admin : public User {
    UserManager& userMgr;
public:
    Admin(const string& uname, const string& pwd, UserManager& mgr);
    void showMenu() override;
    bool handleAdminChoice(int choice, QuizManager& qm);
};

class Student : public User {
    UserManager& userMgr;
public:
    Student(const string& uname, const string& pwd, UserManager& mgr);
    void showMenu() override;
    bool handleStudentChoice(int choice, QuizManager& qm);
};

#endif