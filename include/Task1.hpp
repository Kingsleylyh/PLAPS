#ifndef Task1_HPP
#define Task1_HPP

#include <string>
using namespace std;

struct Learner {
    string id;
    string name;
    string currentTopic;
};

struct Node {
    Learner data;
    Node* next;
};

struct QuizRecord {
    string learnerID;
    string topic;
    int score;
    bool passed;
    int timeSpent;
    string timestamp;
};

class SessionManagement {
private:
    Node* head;
    Learner* sessionQueue;
    int capacity;
    int front, rear, count;

public:
    SessionManagement(int maxCapacity);
    ~SessionManagement();
    
    Node* getRegistrationHead() { return head; }

    void handleTask1Menu();
    void registerLearner(string id, string name);
    void activeSession();
    void exitSession();
    void displayAll();
    string getTopicForLearner(string id);
    void completeSessionFlow(string id, int score, int timeTaken);
    string getNameForLearner(string id);
};

#endif
