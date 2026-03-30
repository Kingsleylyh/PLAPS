# PLAPS

Programming Learning Analytics & Personalisation System (PLAPS) is a C++ console-based system for managing programming learners, running quiz sessions, logging performance, and identifying at-risk learners.

## Project Overview

PLAPS simulates a learning flow:

1. Register learners and manage active session capacity.
2. Run topic-based quiz activities with undo/backtracking support.
3. Record activity history in a fixed-size log and export results.
4. Compute risk scores, rank learners, and export recommendations.

## Features

- Learner registration and waiting lobby management.
- Active session queue with capacity handling and learner exit.
- Topic-based quizzes such as `Java`, `Python`, `C++`, `HTML` with 5 questions each.
- Undo last answered question during a quiz session.
- Fixed-size circular activity log, old records will be replaced when full.
- Filter activity logs by student ID.
- Export activity logs to `dataset/data.csv`.
- Risk score calculation and ranking for at-risk learners.
- Export risk report to `dataset/risk_report.csv`.

## Data Structures Used

- Task 1 (`SessionManagement`): Singly linked list and array-based active queue.
- Task 2 (`ActivityNavigation`): Stack for quiz history and undo.
- Task 3 (`ActivityLogging`): Circular queue for recent activity logs.
- Task 4 (`AtRiskManager`): Array and bubble sort for priority ranking.

## Clone the Repository

```bash
git clone https://github.com/Kingsleylyh/PLAPS.git
cd PLAPS
```

## Build Guide

### Reminder (Windows)

Before building on Windows, ensure that you have:

1. Installed MinGW (with `g++`).
2. Added MinGW `bin` folder to your system `PATH` environment variable.

### Windows (MinGW g++)

```powershell
g++ *.cpp -o main.exe
```

Run:

```powershell
./main
```

### Linux/macOS (g++)

```bash
g++ *.cpp -o main
./main
```

## License

This project is licensed under the MIT License. See `LICENSE` for details.
