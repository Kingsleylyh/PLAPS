#include <iomanip>
#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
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

void ActivityLogging::handleTask3Menu() {
    int choice;
    string searchID;

    do {
        cout << "\n==========================================";
        cout << "\n   3. ACTIVITY & PERFORMANCE HISTORY";
        cout << "\n==========================================";
        cout << "\n1. View All Current Activity Logs";
        cout << "\n2. Search Logs by Student ID";
        cout << "\n3. Export Logs to Data File";
        cout << "\n0. Return to Main Menu";
        cout << "\nSelect an option: ";
        cin >> choice;

        switch (choice) {
            case 1: displayLogs(); break;
            case 2:
                cout << "Enter Student ID to filter: ";
                cin >> searchID;
                filterLogsByID(searchID);
                break;
            case 3: exportData(); cout << "Data exported\n"; break;
            case 0: break;
            default: cout << "Invalid Input\n";
        }
    } while (choice != 0);
}

void ActivityLogging::addLog(string id, string name, string topic, int score, int timeTaken) {
    rear = (rear + 1) % maxSize;
    
    logQueue[rear].studentID = id;
    logQueue[rear].name = name;
    logQueue[rear].topic = topic;
    logQueue[rear].score = score;
    logQueue[rear].timeSpent = timeTaken;
    logQueue[rear].passed = (score >= 60);

    time_t now = time(0);
    char* dt = ctime(&now);
    string ts(dt);
    logQueue[rear].timestamp = ts.substr(0, ts.length() - 1);

    if (currentCount < maxSize) {
        currentCount++;
    } else {
        front = (front + 1) % maxSize; 
    }
}

void ActivityLogging::displayLogs() {
    if (currentCount == 0) {
        cout << "No activity logs currently\n";
        return;
    }

    cout << "\n" << setfill('=') << setw(85) << "" << setfill(' ') << endl;
    cout << left << setw(10) << "ID" << setw(12) << "Name" << setw(10) << "Topic" 
         << setw(8) << "Score" << setw(10) << "Status" << setw(10) << "Time(s)" << "Timestamp" << endl;
    cout << setfill('-') << setw(85) << "" << setfill(' ') << endl;
    
    for (int i = 0; i < currentCount; i++) {
        int index = (front + i) % maxSize;
        cout << left << setw(10) << logQueue[index].studentID 
             << setw(12) << logQueue[index].name 
             << setw(10) << logQueue[index].topic 
             << setw(8) << logQueue[index].score 
             << setw(10) << (logQueue[index].passed ? "PASS" : "FAIL")
             << setw(10) << logQueue[index].timeSpent
             << logQueue[index].timestamp << endl;
    }
}

void ActivityLogging::filterLogsByID(string id) {
    bool found = false;
    cout << "\n--- Results for ID: " << id << " ---\n";
    
    for (int i = 0; i < currentCount; i++) {
        int index = (front + i) % maxSize;
        if (logQueue[index].studentID == id) {
            cout << "Topic: " << logQueue[index].topic 
                 << " | Score: " << logQueue[index].score 
                 << " | Status: " << (logQueue[index].passed ? "PASS" : "FAIL")
                 << " | Time: " << logQueue[index].timeSpent << "s" << endl;
            found = true;
        }
    }
    if (!found) cout << "No records found for " << id << endl;
}

void ActivityLogging::exportData() {
    ofstream outFile("dataset/data.csv", ios::trunc);

    outFile << "StudentID,Name,Topic,Score,Passed,TimeSpent,Timestamp\n";

    for (int i = 0; i < currentCount; i++) {
        int index = (front + i) % maxSize;
        outFile << logQueue[index].studentID << "," 
                << logQueue[index].name << "," 
                << logQueue[index].topic << "," 
                << logQueue[index].score << ","
                << (logQueue[index].passed ? "Yes" : "No") << ","
                << logQueue[index].timeSpent << ","
                << logQueue[index].timestamp << "\n";
    }
    outFile.close();
    cout << "Exported " << currentCount << " logs to dataset/data.csv\n";
}