#include "include/Task4.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>

AtRiskManager::AtRiskManager(int cap) {
    capacity = cap;
    riskList = new RiskProfile[capacity];
    count = 0;
}

AtRiskManager::~AtRiskManager() {
    delete[] riskList;
}

void AtRiskManager::RiskAnalysis() {
    count = 0; 
    ifstream inFile("dataset/data.csv");

    string line, header;
    getline(inFile, header);

    while (getline(inFile, line) && count < capacity) {
        stringstream ss(line);
        string id, name, topic, scoreStr, passedStr, timeStr, timestamp;

       getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, topic, ',');
        getline(ss, scoreStr, ',');
        getline(ss, passedStr, ',');
        getline(ss, timeStr, ',');
        getline(ss, timestamp, ',');

        int score = stoi(scoreStr);
        int timeTaken = stoi(timeStr);

        RiskProfile rp;
        rp.id = id;
        rp.name = name;
        rp.topic = topic;
        rp.score = stoi(scoreStr);
        rp.passed = (passedStr == "1" || passedStr == "Yes"); 
        rp.timeSpent = stoi(timeStr);
        rp.timestamp = timestamp;
        
        int performanceGap = 100 - score;
        int timeFactor = (timeTaken > 120) ? 25 : (timeTaken > 60 ? 10 : 0);
        rp.riskScore = performanceGap + timeFactor;

        if (rp.riskScore >= 75) rp.status = "CRITICAL";
        else if (rp.riskScore >= 45) rp.status = "WARNING";
        else rp.status = "STABLE";

        rp.suggestion = getIndividualRecommendation(score, timeTaken);
        
        riskList[count++] = rp;
    }
    inFile.close();

    sortRiskLevel();
}

string AtRiskManager::getIndividualRecommendation(int score, int time) {
    if (score < 40) return "Action: Repeat topic and see tutor.";
    if (score < 60) return "Action: Attempt the activity.";
    if (time > 150) return "Action: Review core concepts to reduce thinking time.";
    if (score >= 60 && score < 80) return "Action: Practice more for consistency.";
    return "Action: Ready for advanced level.";
}

// ACTION: Manual Ranking (Bubble Sort)
void AtRiskManager::sortRiskLevel() {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (riskList[j].riskScore < riskList[j + 1].riskScore) {
                RiskProfile temp = riskList[j];
                riskList[j] = riskList[j + 1];
                riskList[j + 1] = temp;
            }
        }
    }
}

void AtRiskManager::displayAtRisk() {
    cout << "\n" << string(85, '=') << "\n";
    cout << left << setw(10) << "ID" << setw(10) << "Risk" << setw(12) << "Status" << "Recommended Action\n";
    cout << string(85, '-') << "\n";

    for (int i = 0; i < count; i++) {
        // We highlight CRITICAL and WARNING as high priority
        cout << left << setw(10) << riskList[i].id 
             << setw(10) << riskList[i].riskScore 
             << setw(12) << riskList[i].status 
             << riskList[i].suggestion << endl;
    }
}

void AtRiskManager::exportRiskReport() {
    ofstream outFile("dataset/data.csv", ios::trunc); 
    
    outFile << "StudentID,Name,Topic,Score,Passed,TimeSpent,Timestamp,RiskScore,Status,Recommendation\n";
    
    for (int i = 0; i < count; i++) {
        outFile << riskList[i].id << "," 
                << riskList[i].name << "," 
                << riskList[i].topic << "," 
                 << riskList[i].score << ","
                << riskList[i].passed << ","
                << riskList[i].timeSpent << ","
                << riskList[i].timestamp << ","
                << riskList[i].riskScore << "," 
                << riskList[i].status << "," 
                << riskList[i].suggestion << "\n";
    }
    
    outFile.close();
    cout << "Data has been updated with Risk Analysis and Recommendations.\n";
}
void AtRiskManager::handleTask4Menu() {
    RiskAnalysis(); 

    int choice;
    do {
        cout << "\n4. AT-RISK LEARNER PRIORITY & RECOMMENDATIONS";
        cout << "\n1. View Ranked Priority List";
        cout << "\n2. Export Risk Report";
        cout << "\n0. Return to Main Menu";
        cout << "\nChoice: ";
        cin >> choice;

        if (choice == 1) displayAtRisk();
        else if (choice == 2) exportRiskReport();
    } while (choice != 0);
}