#ifndef Task2_HPP
#define Task2_HPP

#include <string>
#include <iostream>

using namespace std;

class SessionManagement;
class ActivityLogging;

struct Activity {
    string activityName;
    string topic;
    int score;
    int difficulty; 
};

struct ActivityNode {
    Activity data;
    ActivityNode* next;
};

class ActivityNavigation {
private:
    ActivityNode* historyStack; 
    int totalCompleted;

    // Quiz Data
    string questions[4][5];
    char answers[4][5];

public:
    ActivityNavigation();
    ~ActivityNavigation(); 

    void initQuizData();
    void startQuiz(string topic);
    void handleTask2Menu(SessionManagement &sessionSys, ActivityLogging &logger);
    void completeActivity(string name, string topic, int score, int diff);
    void undoLastActivity(); 
    void displayProgress();
};

#endif