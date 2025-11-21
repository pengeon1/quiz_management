#ifndef QUESTION_H
#define QUESTION_H

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include "Exceptions.h"

using namespace std;

class Question {
protected:
    string text;
    int points;
    string correctAnswer;
public:
    Question(const string& qtext, int pts, const string& corr);
    virtual ~Question() = default;
    virtual void display() const = 0;
    virtual bool checkAnswer(const string& userAnswer) const = 0;
    string getText() const;
    int getPoints() const;
    string getCorrectAnswer() const;
    friend ostream& operator<<(ostream& os, const Question& q);
};

class MCQ : public Question {
    vector<string> options;
public:
    MCQ(const string& qtext, int pts, const string& corr, const vector<string>& opts);
    void display() const override;
    bool checkAnswer(const string& userAnswer) const override;
};

class TFQuestion : public Question {
public:
    TFQuestion(const string& qtext, int pts, bool corr);
    void display() const override;
    bool checkAnswer(const string& userAnswer) const override;
};

class SAQ : public Question {
public:
    SAQ(const string& qtext, int pts, const string& corr);
    void display() const override;
    bool checkAnswer(const string& userAnswer) const override;
};

#endif