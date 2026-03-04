#ifndef Task4_HPP
#define Task4_HPP

#include <string>

using namespace std;

struct RiskProfile {
    string id;
    string name;
    string topic;
    int score;
    bool passed;
    int timeSpent;
    string timestamp;
    int riskScore;      
    string status;      
    string suggestion;
};

class AtRiskManager {
private:
    RiskProfile* riskList; 
    int count;
    int capacity;

    void addRiskProfile(RiskProfile rp);
    void sortRiskLevel();
    string getIndividualRecommendation(int score, int time);

public:
    AtRiskManager(int cap = 10);
    ~AtRiskManager();

    void RiskAnalysis();
    void displayAtRisk();
    void exportRiskReport();
    void handleTask4Menu();
};

#endif