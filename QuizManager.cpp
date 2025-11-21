#include "QuizManager.h"
#include "User.h"
#include <iostream>
#include <limits>
#include <thread>
#include <chrono>

using namespace std;

QuizSet::QuizSet(const string& name) : setName(name), totalPoints(0) {}
QuizSet::~QuizSet() { 
    for (auto q : questions) 
        delete q; 
}

void QuizSet::addQuestion(Question* q) { 
    questions.push_back(q); 
    totalPoints += q->getPoints(); 
}

int QuizSet::takeQuiz() {
    int score = 0;
    Utilities::printTitle("Quiz: " + setName);
    Utilities::showLoading("Loading Questions");
    for (auto q : questions) {
        try {
            cout << MAGENTA << "\n---------------------------------------\n" << RESET;
            cout << *q << endl;
            string ans;
            cout << MAGENTA << "Your answer: " << RESET;

            getline(cin, ans);
            
            if (q->checkAnswer(ans)) {
                score += q->getPoints();
                cout << GREEN << "Correct! +" << q->getPoints() << " pts" << RESET << endl;
            } 
            else 
                cout << RED << "Wrong! Correct: " << q->getCorrectAnswer() << RESET << endl;
        } 
        catch (const InvalidAnswerException& e) {
            cout << RED << "Error: " << e.what() << RESET << endl;
        }
        this_thread::sleep_for(chrono::milliseconds(500));
    }
    cout << BLUE << "\nCompleted! Score: " << score << "/" << totalPoints << RESET << endl;
    return score;
}

string QuizSet::getName() const { 
    return setName; 
}

int QuizSet::getTotalPoints() const { 
    return totalPoints; 
}

size_t QuizSet::getNumQuestions() const { 
    return questions.size(); 
}

bool Admin::handleAdminChoice(int choice, QuizManager& qm) {
    if (choice == 8) return true;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); 

    switch (choice) {
        case 1: {
            string name; cout << YELLOW << "Quiz Name: " << RESET; getline(cin, name);
            qm.getQuizzes().push_back(new QuizSet(name));
            cout << GREEN << "Created!" << RESET << endl; break;
        }
        case 2: {
            auto* quiz = qm.selectQuiz();
            if (!quiz) 
                break;
            
            cout << YELLOW << "Type (1:MCQ, 2:TF, 3:SAQ): " << RESET;
            int type; cin >> type; 
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
            string text; cout << YELLOW << "Text: " << RESET; getline(cin, text);
            
            int pts; cout << YELLOW << "Points: " << RESET; cin >> pts; 

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
            if (type == 1) {
                vector<string> opts(4);
                for (int i=0; i<4; i++) { 
                    cout << "Opt " << char('A'+i) << ": "; 
                    getline(cin, opts[i]); 
                }
                string c; cout << "Correct (A-D): "; getline(cin, c);
                if(!c.empty()) 
                    quiz->addQuestion(new MCQ(text, pts, opts[toupper(c[0])-'A'], opts));
            } 
            else if (type == 2) {
                int t; cout << "1=True, 0=False: "; cin >> t;
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // FIX
                quiz->addQuestion(new TFQuestion(text, pts, t));
            } 
            else if (type == 3) {
                string c; cout << "Answer: "; getline(cin, c);
                quiz->addQuestion(new SAQ(text, pts, c));
            }
            cout << GREEN << "Added!" << RESET << endl; break;
        }
        case 3: {
            qm.getLeaderboard().displayGlobal(); 
            break;
        }
        case 4: {
            string n; 
            cout << "Quiz Name: "; 
            getline(cin, n); 
            qm.getLeaderboard().displayPerQuiz(n); 
            break;
        }
        case 5: {
            for(const auto& u : userMgr.getAllUsernames()) 
                cout << BLUE << u << RESET << endl;
            break;
        }
        case 6: {
            string n; 
            cout << "User: "; 
            getline(cin, n); 
            if(n!=username) 
                userMgr.deleteUser(n);
            break;
        }
        case 7: {
            for(auto q : qm.getQuizzes()) 
                cout << q->getName() << ": " << q->getNumQuestions() << " Qs\n"; 
            break;
        }
    }
    return false;
}

bool Student::handleStudentChoice(int choice, QuizManager& qm) {
    if (choice == 5) 
        return true;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    switch (choice) {
        case 1: {
            auto* q = qm.selectQuiz();
            if (q) 
                qm.getLeaderboard().addScore(Score(username, q->takeQuiz(), q->getName()));
            break;
        }
        case 2: {
            qm.getLeaderboard().displayPersonal(username); 
            break;
        }
        case 3: {
            qm.getLeaderboard().displayGlobal(); 
            break;
        }
        case 4: { 
            string n; 
            cout << "Quiz Name: "; 
            getline(cin, n); 
            qm.getLeaderboard().displayPerQuiz(n); 
            break; 
        }
    }
    return false;
}

void QuizManager::initSampleQuizzes() {
    auto basic = new QuizSet("General Knowledge");
    basic->addQuestion(new MCQ("Sky color?", 10, "Blue", {"Red", "Blue", "Green", "Yellow"}));
    basic->addQuestion(new TFQuestion("Is C++ compiled?", 5, true));
    quizzes.push_back(basic);
}

QuizSet* QuizManager::selectQuiz() {
    if (quizzes.empty()) return nullptr;
    cout << GREEN << "\nQuizzes:" << RESET << endl;
    for (size_t i = 0; i < quizzes.size(); ++i)
        cout << BLUE << (i + 1) << ". " << quizzes[i]->getName() << RESET << endl;
    
    int c; 
    cout << MAGENTA << "Select: " << RESET; cin >> c;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (c < 1 || c > (int)quizzes.size()) 
        return nullptr;
    return quizzes[c - 1];
}

QuizManager::QuizManager() {
    initSampleQuizzes();
    try { 
        userMgr.registerUser("admin", "admin123", true); 
    } 
    catch (...) {

    }
}

QuizManager::~QuizManager() {
    for (auto q : quizzes) 
        delete q;
    delete currentUser;
}

void QuizManager::run() {
    while (true) {
        try {
            if (!currentUser) {
                Utilities::printMenu("System Login", {"Login", "Register", "Exit"});
                int choice; cin >> choice; 
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                if (choice == 3) 
                    break;
                string u, p;
                cout << YELLOW << "User: " << RESET; getline(cin, u);
                cout << YELLOW << "Pass: " << RESET; getline(cin, p);
                
                Utilities::showLoading("Verifying");
                
                if (choice == 1) {
                    bool admin = userMgr.authenticate(u, p);
                    currentUser = admin ? (User*)new Admin(u, p, userMgr) : new Student(u, p, userMgr);
                    cout << GREEN << "Logged in successfully!" << RESET << endl;
                } 
                else {
                    userMgr.registerUser(u, p, false);
                    cout << GREEN << "Registered successfully! Please Login." << RESET << endl;
                }
            } 
            else {
                currentUser->showMenu();
                int c; cin >> c;
                
                bool logout = currentUser->isAdminUser() ? 
                    static_cast<Admin*>(currentUser)->handleAdminChoice(c, *this) : 
                    static_cast<Student*>(currentUser)->handleStudentChoice(c, *this);
                
                if (logout) { 
                    Utilities::showLoading("Logging out");
                    delete currentUser; 
                    currentUser = nullptr; 
                }
            }
        } 
        catch (const exception& e) {
            cout << RED << e.what() << RESET << endl; 
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

Leaderboard& QuizManager::getLeaderboard() { 
    return lb; 
}

vector<QuizSet*>& QuizManager::getQuizzes() { 
    return quizzes; 
}

UserManager& QuizManager::getUserManager() { 
    return userMgr; 
}