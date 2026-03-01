#include <iomanip>
#include <iostream>
#include <string>
#include <fstream>
#include "include/Task3.hpp"

using namespace std;

ActivityLogging::ActivityLogging(int size) {
    maxSize = size;
    logQueue = new LogEntry[maxSize];
    front = 0;
    rear = -1;
    currentCount = 0;
}

ActivityLogging::~ActivityLogging() {
    delete[] logQueue;
}

void ActivityLogging::addLog(string id, string name, string topic, int score) {
    rear = (rear + 1) % maxSize;
    
    logQueue[rear].studentID = id;
    logQueue[rear].name = name;
    logQueue[rear].topic = topic;
    logQueue[rear].score = score;

    if (currentCount < maxSize) {
        currentCount++;
    } else {
        front = (front + 1) % maxSize;
    }
    
    exportData();
}

void ActivityLogging::displayLogs() {
    if (currentCount == 0) {
        cout << "No logs available.\n";
        return;
    }

    cout << "\n--- System Logs ---\n";
    cout << left << setw(10) << "ID" << setw(10) << "Name" << setw(10) << "Topic" << setw(8) << "Score" << endl;
    
    for (int i = 0; i < currentCount; i++) {
        int index = (front + i) % maxSize;
        cout << left << setw(10) << logQueue[index].studentID 
             << setw(10) << logQueue[index].name 
             << setw(10) << logQueue[index].topic 
             << setw(8) << logQueue[index].score << endl;
    }
}

void ActivityLogging::exportData() {
    ofstream outFile("dataset/data.csv");
    if (!outFile) return;

    outFile << "StudentID,Name,Topic,Score\n";
    for (int i = 0; i < currentCount; i++) {
        int index = (front + i) % maxSize;
        outFile << logQueue[index].studentID << "," 
                << logQueue[index].name << "," 
                << logQueue[index].topic << "," 
                << logQueue[index].score << "\n";
    }
    outFile.close();
}