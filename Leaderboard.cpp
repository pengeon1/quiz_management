#include "Leaderboard.h"
#include "Utilities.h"

Score::Score(const string& name, int pts, const string& qname){
    studentName=name;
    points=pts;
    quizName=qname; 
}

string Score::getStudentName() const{ 
    return studentName; 
}
int Score::getPoints() const{ 
    return points;
}
string Score::getQuizName() const{ 
    return quizName; 
}

ostream& operator<<(ostream& os, const Score& s){
    os << s.studentName << ": " << s.points << " (Quiz: " << s.quizName << ")";
    return os;
}

void Leaderboard::addScore(const Score& score) {
    string name = score.getStudentName();
    string qname = score.getQuizName();
    if (scores[name].count(qname) && score.getPoints() <= scores[name].at(qname).getPoints()) 
        return;
    scores[name].erase(qname); 
    scores[name].emplace(qname, score);
}

void Leaderboard::displayGlobal() const {
    cout << GREEN << "\n--- Global Leaderboard ---" << RESET << endl;
    vector<pair<string, int>> sorted;
    for (const auto& stu : scores){
        int total = 0;
        for (const auto& q : stu.second) 
            total += q.second.getPoints();
        sorted.emplace_back(stu.first, total);
    }
    sort(sorted.begin(), sorted.end(), [](const auto& a, const auto& b){return a.second > b.second;});
    for (size_t i = 0; i < sorted.size(); ++i)
        cout << BLUE << (i + 1) << ". " << sorted[i].first << ": " << sorted[i].second << RESET << endl;
}

void Leaderboard::displayPerQuiz(const string& qname) const {
    cout << GREEN << "\n--- " << qname << " Leaderboard ---" << RESET << endl;
    vector<pair<string, int>> sorted;
    for (const auto& stu : scores) {
        if (stu.second.count(qname))
            sorted.emplace_back(stu.first, stu.second.at(qname).getPoints());
    }
    sort(sorted.begin(), sorted.end(), [](const auto& a, const auto& b) { return a.second > b.second; });
    for (size_t i = 0; i < sorted.size(); ++i)
        cout << BLUE << (i + 1) << ". " << sorted[i].first << ": " << sorted[i].second << RESET << endl;
}

void Leaderboard::displayPersonal(const string& name) const {
    if (scores.count(name)) {
        cout << GREEN << "\nYour Scores:" << RESET << endl;
        for (const auto& q : scores.at(name)) 
            cout << BLUE << q.second << RESET << endl;
    }
    else 
        cout << YELLOW << "No scores yet." << RESET << endl;
}