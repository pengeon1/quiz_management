#include "User.h"
#include "UserManager.h"
#include "QuizManager.h"
#include "Utilities.h"
#include <vector>

User::User(const string& uname, const string& pwd, bool admin){
    username=uname; 
    password=pwd; 
    isAdmin=admin;
}

string User::getUsername() const{ 
    return username;
}

bool User::isAdminUser() const{
    return isAdmin;
}

ostream& operator<<(ostream& os, const User& user){
    os << user.username << " (" << (user.isAdmin ? "Admin" : "Student") << ")";
    return os;
}

Admin::Admin(const string& uname, const string& pwd, UserManager& mgr) : User(uname, pwd, true), userMgr(mgr) {}

void Admin::showMenu() {
    Utilities::printMenu("Admin Menu", {
        "Add New Quiz Set", "Add Question to Quiz", "Global Leaderboard",
        "Quiz Leaderboard", "View Users", "Delete User", "Quiz Stats", "Logout"
    });
}

Student::Student(const string& uname, const string& pwd, UserManager& mgr) : User(uname, pwd, false), userMgr(mgr) {}

void Student::showMenu() {
    Utilities::printMenu("Student Menu", {
        "Start Quiz", "My Scores", "Global Leaderboard", "Quiz Leaderboard", "Logout"
    });
}