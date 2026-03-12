#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
#include "include/Task2.hpp"
#include "include/Task1.hpp"
#include "include/Task3.hpp"

using namespace std;

ActivityNavigation::ActivityNavigation() {
    historyStack = nullptr;
    totalCompleted = 0;
    initQuizData();
}

ActivityNavigation::~ActivityNavigation() {
    while (historyStack != nullptr) {
        ActivityNode* temp = historyStack;
        historyStack = historyStack->next;
        delete temp;
    }
}

void ActivityNavigation::initQuizData() {

    questions[0][0] = "Java is a platform-independent language? (T/F)"; answers[0][0] = 'T';
    questions[0][1] = "Which keyword is used for classes? (A) class (B) struct"; answers[0][1] = 'A';
    questions[0][2] = "Does Java support multiple inheritance? (T/F)"; answers[0][2] = 'F';
    questions[0][3] = "What is the entry point? (A) start() (B) main()"; answers[0][3] = 'B';
    questions[0][4] = "Is String a primitive type in Java? (T/F)"; answers[0][4] = 'F';

    questions[1][0] = "Python uses indentation for blocks? (T/F)"; answers[1][0] = 'T';
    questions[1][1] = "Which function prints text? (A) print() (B) echo()"; answers[1][1] = 'A';
    questions[1][2] = "Is Python a compiled language? (T/F)"; answers[1][2] = 'F';
    questions[1][3] = "Keyword for functions? (A) func (B) def"; answers[1][3] = 'B';
    questions[1][4] = "Lists are immutable? (T/F)"; answers[1][4] = 'F';

    questions[2][0] = "C++ was developed by Bjarne Stroustrup? (T/F)"; answers[2][0] = 'T';
    questions[2][1] = "Which operator is used for pointers? (A) * (B) &"; answers[2][1] = 'A';
    questions[2][2] = "Is C++ a low-level language? (T/F)"; answers[2][2] = 'F';
    questions[2][3] = "Keyword for output? (A) cin (B) cout"; answers[2][3] = 'B';
    questions[2][4] = "C++ supports OOP? (T/F)"; answers[2][4] = 'T';

    questions[3][0] = "HTML stands for HyperText Markup Language? (T/F)"; answers[3][0] = 'T';
    questions[3][1] = "Which tag is for a link? (A) <a> (B) <link>"; answers[3][1] = 'A';
    questions[3][2] = "Is <img> a self-closing tag? (T/F)"; answers[3][2] = 'T';
    questions[3][3] = "Tag for largest heading? (A) <h6> (B) <h1>"; answers[3][3] = 'B';
    questions[3][4] = "Is HTML a programming language? (T/F)"; answers[3][4] = 'F';
}

void ActivityNavigation::handleTask2Menu(SessionManagement &sessionSys, ActivityLogging &logger) {
    string scanID;
    cout << "Enter Student ID to start: ";  
    cin >> scanID;

    string topic = sessionSys.getTopicForLearner(scanID);
    string studentName = sessionSys.getNameForLearner(scanID);

    if (topic == "None") {
        cout << "Access Denied! Either not in queue or not your turn.\n";
        return; 
    }

    while (historyStack != nullptr) {
        ActivityNode* temp = historyStack;
        historyStack = historyStack->next;
        delete temp;
    }
    totalCompleted = 0;

    cout << "Welcome " << studentName << "! Preparing your " << topic << " quiz\n";
    
    int topicIdx = -1;
    if (topic == "Java") topicIdx = 0;
    else if (topic == "Python") topicIdx = 1;
    else if (topic == "C++") topicIdx = 2;
    else if (topic == "HTML") topicIdx = 3;

    int currentQ = 0;
    char userAns;
    int totalScore = 0;

    time_t startTime = time(0);

    while (currentQ < 5) {
        bool validAction = false;

        while (!validAction) {
            cout << "\nQuestion " << currentQ + 1 << ": " << questions[topicIdx][currentQ];
            cout << "\nAnswer ('U' to Undo): ";
            cin >> userAns;
            userAns = toupper(userAns);

            if (userAns == 'U') {
                if (historyStack != nullptr) {
                    int undoScore = historyStack->data.score;
                    undoLastActivity();
                    totalScore -= undoScore;
                    currentQ--;
                    validAction = true; 
                } else {
                    cout << "Cannot Undo!\n";
                }
            } 
            else if (userAns == 'A' || userAns == 'B' || userAns == 'T' || userAns == 'F') {
                int points = (userAns == answers[topicIdx][currentQ]) ? 20 : 0;
                totalScore += points;
                completeActivity("Q" + to_string(currentQ + 1), topic, points, 1);
                currentQ++;
                validAction = true;
            } 
            else {
                cout << "Invalid Input!\n";
            }
        }
    }
    time_t endTime = time(0);
    int timeSpent = difftime(endTime, startTime);

    logger.addLog(scanID, studentName, topic, totalScore, timeSpent);
    sessionSys.completeSessionFlow(scanID, totalScore, timeSpent);
}

void ActivityNavigation::completeActivity(string name, string topic, int score, int diff) {
    ActivityNode* newNode = new ActivityNode();
    newNode->data = {name, topic, score, diff};
    newNode->next = historyStack;
    historyStack = newNode;
    totalCompleted++;
}

void ActivityNavigation::undoLastActivity() {
    ActivityNode* temp = historyStack;
    historyStack = historyStack->next;
    delete temp;
    totalCompleted--;
    cout << "Return to previous question\n";
}

void ActivityNavigation::displayProgress() {
    cout << "\n--- Your Session History ---\n";
    ActivityNode* curr = historyStack;
    while (curr) {
        cout << curr->data.activityName << ": " << curr->data.score << " pts\n";
        curr = curr->next;
    }
}