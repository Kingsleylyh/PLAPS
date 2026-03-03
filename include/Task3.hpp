#ifndef Task3_HPP
#define Task3_HPP

#include <string>

using namespace std;

struct LogEntry {
    string studentID;
    string name;
    string topic;
    int score;
    int timeSpent;
    bool passed;
    string timestamp;
};

class ActivityLogging {
private:
    LogEntry* logQueue;
    int maxSize;
    int front;
    int rear;
    int currentCount;

public:
    ActivityLogging(int size = 10);
    ~ActivityLogging();

    void addLog(string id, string name, string topic, int score, int time);
    void displayLogs();
    void filterLogsByID(string id);
    void exportData();
    void handleTask3Menu();
};

#endif
