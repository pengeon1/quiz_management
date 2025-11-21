#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include <map>
#include <vector>
#include <string>
#include <algorithm>
#include <iostream>

using namespace std;

class Score {
    string studentName;
    int points;
    string quizName;
public:
    Score(const string& name, int pts, const string& qname);
    string getStudentName() const;
    int getPoints() const;
    string getQuizName() const;
    friend ostream& operator<<(ostream& os, const Score& s);
};

class Leaderboard {
    map<string, map<string, Score>> scores;
public:
    Leaderboard() = default;
    ~Leaderboard() = default;
    void addScore(const Score& score);
    void displayGlobal() const;
    void displayPerQuiz(const string& qname) const;
    void displayPersonal(const string& name) const;
};

#endif