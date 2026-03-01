#ifndef Task3_HPP
#define Task3_HPP

#include <string>
#include <iostream>
#include <fstream>

using namespace std;

struct LogEntry {
    string studentID;
    string name;
    string topic;
    int score;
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

    void addLog(string id, string name, string topic, int score);
    void displayLogs();
    void exportData();
};

#endif