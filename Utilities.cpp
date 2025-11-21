#include "Utilities.h"

void Utilities::printBorder(int width){
    cout << MAGENTA << BORDER_TL;
    for (int i = 0; i < width - 2; ++i) 
        cout << BORDER_H;
    cout << BORDER_TR << RESET << endl;
}

void Utilities::printTitle(const string& title, int width) {
    printBorder(width);
    cout << MAGENTA << BORDER_V << "     " << RESET << CYAN << title << string(max(0, (int)(width - 7 - title.size())), ' ')  << MAGENTA << BORDER_V << RESET << endl;
    cout << MAGENTA << BORDER_BL;
    for (int i = 0; i < width - 2; ++i)
        cout << BORDER_H;
    cout << BORDER_BR << RESET << endl;
}

void Utilities::printMenu(const string& title, const vector<string>& options, int width) {
    cout << "\n";
    printTitle(title, width);
    for (size_t i = 0; i < options.size(); ++i) {
        cout << MAGENTA << BORDER_V << RESET << " ";
        cout << YELLOW << (i + 1) << ". " << RESET << options[i];
        int spaces = width - 3 - (3 + options[i].length());
        if (spaces > 0) cout << string(spaces, ' ');
        cout << MAGENTA << BORDER_V << RESET << endl;
    }
    cout << MAGENTA << BORDER_BL;
    for (int i = 0; i < width - 2; ++i)
        cout << BORDER_H;
    cout << BORDER_BR << RESET << endl;
}

void Utilities::showLoading(const string& msg) {
    cout << CYAN << msg << " " << RESET;
    for (int i = 0; i < 3; ++i) {
        cout << BOLD << CYAN << "." << flush;
        this_thread::sleep_for(chrono::milliseconds(400));
    }
    cout << RESET << endl;
}