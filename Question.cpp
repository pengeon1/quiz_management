#include "Question.h"
#include "Utilities.h"

Question::Question(const string& qtext, int pts, const string& corr) : text(qtext), points(pts), correctAnswer(corr) {}

string Question::getText() const{ 
    return text; 
}
int Question::getPoints() const{ 
    return points; 
}
string Question::getCorrectAnswer() const{ 
    return correctAnswer; 
}

ostream& operator<<(ostream& os, const Question& q) { 
    q.display(); 
    return os; 
}

MCQ::MCQ(const string& qtext, int pts, const string& corr, const vector<string>& opts) : Question(qtext, pts, corr), options(opts) {
    if (options.size() < 2) 
        throw invalid_argument("MCQ needs at least 2 options");
}

void MCQ::display() const {
    cout << CYAN << text << RESET << endl;
    for (size_t i = 0; i < options.size(); ++i)
        cout << YELLOW << (char)('A' + i) << ". " << options[i] << RESET << endl;
}

bool MCQ::checkAnswer(const string& userAnswer) const {
    if (userAnswer.empty()) 
        throw InvalidAnswerException("No answer provided!");
    char ch = toupper(userAnswer[0]);
    size_t idx = ch - 'A';
    if (idx >= options.size()) 
        throw InvalidAnswerException("Invalid option selected!");
    return options[idx] == correctAnswer;
}

TFQuestion::TFQuestion(const string& qtext, int pts, bool corr) : Question(qtext, pts, corr ? "TRUE" : "FALSE") {}

void TFQuestion::display() const {
    cout << CYAN << text << RESET << endl;
    cout << YELLOW << "True/False?" << RESET << endl;
}

bool TFQuestion::checkAnswer(const string& userAnswer) const {
    if (userAnswer.empty()) throw InvalidAnswerException("No answer provided!");
    string norm = userAnswer;
    transform(norm.begin(), norm.end(), norm.begin(), ::toupper);
    if (norm != "TRUE" && norm != "FALSE") throw InvalidAnswerException("Answer must be True or False!");
        return norm == correctAnswer;
}

SAQ::SAQ(const string& qtext, int pts, const string& corr) : Question(qtext, pts, corr) {}

void SAQ::display() const {
    cout << CYAN << text << RESET << endl;
    cout << YELLOW << "Short answer:" << RESET << endl;
}

bool SAQ::checkAnswer(const string& userAnswer) const {
    if (userAnswer.empty()) throw InvalidAnswerException("No answer provided!");
    string u = userAnswer, c = correctAnswer;
    transform(u.begin(), u.end(), u.begin(), ::tolower);
    transform(c.begin(), c.end(), c.begin(), ::tolower);
    return c.find(u) != string::npos || u.find(c) != string::npos;
}