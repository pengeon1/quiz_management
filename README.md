# Quiz Management System

A comprehensive C++ quiz management system with role-based access control, multiple question types, and leaderboard functionality.

## Features

### Core Features
- **Role-based Access**: Admin and Student roles with different privileges
- **Multiple Question Types**: MCQ, True/False, and Short Answer questions
- **Quiz Management**: Create, manage, and take quizzes
- **Leaderboard System**: Global and per-quiz rankings
- **User Management**: Register, login, and user administration

### Admin Features
- Create new quiz sets
- Add questions to quizzes
- View all users and delete users
- View quiz statistics
- Access global and per-quiz leaderboards

### ➢ Student Features
- Take available quizzes
- View personal scores
- Compete on leaderboards
- Track progress across multiple quizzes

## Project Structure

**quiz-management-system/** <br>
**├── compile.sh                # Shell script to compile the project <br>
│ <br>
├── main.cpp                  # Entry point of the application <br>
│ <br>
├── Exceptions.h              # Custom exception classes <br>
│ <br>
├── Leaderboard.d.cpp         # Implementation of leaderboard data structures <br>
├── Leaderboard.d.h           # Definitions for leaderboard data structures <br>
│ <br>
├── Question.cpp              # Implementation of Question class <br>
├── Question.h                # Definition of Question class <br>
│ <br>
├── QuizManager.cpp           # Core quiz management logic (implementation) <br>
├── QuizManager.h             # Quiz management class definitions <br>
│ <br>
├── QuizSet.cpp               # Implementation of quiz set handling <br>
├── QuizSet.h                 # Definitions related to quiz sets <br>
│ <br>
├── User.cpp                  # Implementation of User class <br>
├── User.h                    # Definition of User class <br>
│ <br>
├── UserManager.cpp           # Implementation of user management logic <br>
├── UserManager.h             # Definitions for user management <br>
│ <br>
├── Utilities.cpp             # Utility/helper functions (implementation) <br>
├── Utilities.h               # Utility/helper functions (definitions)**


## Installation & Compilation
```
# Make the script executable
chmod +x compile.sh

# Compile the project
./compile.sh

./quiz_system
```

## Default Login Credentials

**Admin:**

    Username: admin
    Password: admin123

**Students:** Register new accounts through the login screen


## Usage Guide
**For Students:**

- Register a new account or login

- Select "Start Quiz" to take available quizzes

- View your scores and leaderboard positions

- Track progress across multiple attempts

<br>

**For Admins:**

- Login with admin credentials

- Create new quiz sets and add questions

- Manage user accounts

- Monitor quiz statistics and leaderboards

- View system-wide performance metrics


## Question Types Supported

*MCQ (Multiple Choice)*

- 4 options (A, B, C, D)

- Single correct answer

*True/False Questions*

- Binary answer selection

- Case-insensitive input

*Short Answer Questions*

- Flexible text matching

- Case-insensitive comparison

- Partial answer acceptance
