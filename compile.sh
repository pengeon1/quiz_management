#!/bin/bash
echo "Compiling..."
g++ -std=c++14 -o quiz_system main.cpp User.cpp UserManager.cpp Question.cpp Leaderboard.cpp QuizManager.cpp Utilities.cpp
echo "Done! Run with: ./quiz_system"