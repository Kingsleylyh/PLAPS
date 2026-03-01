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
    void joinSession(string id);
    void exitSession();
    void displayAll();
    string getTopicForLearner(string id);
    void completeSessionFlow(string id, int score);
    string getNameForLearner(string id);
};

#endif