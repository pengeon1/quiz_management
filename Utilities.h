#ifndef UTILITIES_H
#define UTILITIES_H

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <thread>
#include <chrono>

using namespace std;

#define RED     "\033[38;5;196m"
#define GREEN   "\033[38;5;46m"
#define YELLOW  "\033[38;5;226m"
#define BLUE    "\033[38;5;45m"
#define MAGENTA "\033[38;5;201m"
#define CYAN    "\033[38;5;51m"
#define RESET   "\033[0m"
#define BOLD    "\033[1m"

#define BORDER_TL "╔"
#define BORDER_TR "╗"
#define BORDER_BL "╚"
#define BORDER_BR "╝"
#define BORDER_H  "═"
#define BORDER_V  "║"

namespace Utilities {
    void printBorder(int width = 40);
    void printTitle(const string& title, int width = 40);
    void printMenu(const string& title, const vector<string>& options, int width = 40);
    void showLoading(const string& msg = "Loading");
}

#endif