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
            case 1:
                displayLogs();
                break;
            case 2:
                cout << "Enter Student ID to filter: ";
                cin >> searchID;
                filterLogsByID(searchID);
                break;
            case 3:
                exportData();
                break;
            case 0:
                cout << "Return to Main Menu\n";
                break;
            default:
                cout << "Invalid Input\n";
        }
    } while (choice != 0);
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
        cout << "No activity logs currently\n";
        return;
    }

    cout << "\n--- [Activity Logs] ---\n";
    cout << left << setw(12) << "ID" << setw(15) << "Name" << setw(10) << "Topic" << setw(8) << "Score" << endl;
    cout << "------------------------------------------------------------\n";
    
    for (int i = 0; i < currentCount; i++) {
        int index = (front + i) % maxSize;
        cout << left << setw(12) << logQueue[index].studentID 
             << setw(15) << logQueue[index].name 
             << setw(10) << logQueue[index].topic 
             << setw(8) << logQueue[index].score << endl;
    }
}

void ActivityLogging::filterLogsByID(string id) {
    if (currentCount == 0) {
        cout << "No logs available to search.\n";
        return;
    }

    bool found = false;
    cout << "\n--- Search Results for ID: " << id << " ---\n";
    cout << left << setw(12) << "ID" << setw(15) << "Name" << setw(10) << "Topic" << setw(8) << "Score" << endl;
    cout << "------------------------------------------------------------\n";

    for (int i = 0; i < currentCount; i++) {
        int index = (front + i) % maxSize;
        if (logQueue[index].studentID == id) {
            cout << left << setw(12) << logQueue[index].studentID 
                 << setw(15) << logQueue[index].name 
                 << setw(10) << logQueue[index].topic 
                 << setw(8) << logQueue[index].score << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "No records found for Student ID: " << id << endl;
    }
}

void ActivityLogging::exportData() {
    ofstream outFile("dataset/data.csv");

    outFile << "StudentID,Name,Topic,Score\n";
    for (int i = 0; i < currentCount; i++) {
        int index = (front + i) % maxSize;
        outFile << logQueue[index].studentID << "," 
                << logQueue[index].name << "," 
                << logQueue[index].topic << "," 
                << logQueue[index].score << "\n";
    }
    outFile.close();
    cout << "Data exported\n";
}
