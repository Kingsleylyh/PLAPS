#include <iostream>
#include <string>
#include <fstream> 
#include "include/Task1.hpp"

using namespace std;

SessionManagement::SessionManagement(int maxCapacity) {
    head = nullptr;
    capacity = maxCapacity;
    sessionQueue = new Learner[capacity]; 
    front = 0;
    rear = -1;
    count = 0;
}

SessionManagement::~SessionManagement() {
    delete[] sessionQueue;
    Node* current = head;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
}

void SessionManagement::activeSession() {
    while (count < capacity && head != nullptr) {
        Node* toMove = head;

        rear++; 
        sessionQueue[rear] = toMove->data;
        count++;

        head = head->next;
        
        cout << "[" << toMove->data.id << "] " << toMove->data.name << " has entered the Active Session.\n";
        delete toMove;
    }
}

void SessionManagement::registerLearner(string id, string name) {
    Node* newNode = new Node();
    newNode->data.id = id;
    newNode->data.name = name;
    newNode->next = nullptr;

    int topicChoice = 0;
    string selectedTopic;
    while (topicChoice < 1 || topicChoice > 4) {
        cout << "\nRegistration for: " << name << endl;
        cout << "Select Learning Topic:\n1. Java\n2. Python\n3. C++\n4. HTML\nChoice: ";
        if (!(cin >> topicChoice)) {
            cin.clear(); cin.ignore(1000, '\n'); topicChoice = 0;
        }
    }

    switch(topicChoice) {
        case 1: selectedTopic = "Java"; break;
        case 2: selectedTopic = "Python"; break;
        case 3: selectedTopic = "C++"; break;
        case 4: selectedTopic = "HTML"; break;
    }
    newNode->data.currentTopic = selectedTopic;

    if (head == nullptr) {
        head = newNode;
    } else {
        Node* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    cout << "[" << id << "] registered and added to Waiting Lobby.\n";
    
    activeSession();
    displayAll();
}

void SessionManagement::handleTask1Menu() {
    int task1Choice;
    string id, name;
    
    do {
        cout << "\n==============================\n";
        cout << "   LEARNER MANAGEMENT SYSTEM  \n";
        cout << "==============================\n";
        cout << "1. Register & Join Lobby \n";
        cout << "2. Exit Active Session\n";
        cout << "3. View Lobby & Active Queue\n";
        cout << "0. Back to Main Menu\n";
        cout << "Select a Feature: ";
        cin >> task1Choice;

        switch(task1Choice) {
            case 1:
                cout << "Enter Student ID (Eg: TP000001): "; cin >> id;
                cout << "Enter Name: "; cin.ignore(); getline(cin, name);
                registerLearner(id, name);
                break;
            case 2:
                exitSession(); 
                break;
            case 3:
                displayAll();
                break;
            case 0:
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (task1Choice != 0);
}

void SessionManagement::exitSession() {
    if (count == 0) {
        cout << "\nNo learners currently in the active session.\n";
        displayAll(); 
        return;
    }

    string idToExit;
    cout << "Enter Student ID to Exit: ";
    cin >> idToExit;

    int foundIndex = -1;

    for (int i = 0; i < count; i++) {
        if (sessionQueue[i].id == idToExit) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex != -1) {
        cout << "\n[" << sessionQueue[foundIndex].id << "] " << sessionQueue[foundIndex].name << " has left the session.\n";
        
        for (int i = foundIndex; i < count - 1; i++) {
            sessionQueue[i] = sessionQueue[i + 1];
        }
        
        rear--; 
        count--;

        activeSession();
    } else {
        cout << "\n ID [" << idToExit << "] not found in the Active Session.\n";
    }
    
    displayAll();
}

void SessionManagement::displayAll() {
    cout << "\n==========================================";
    cout << "\n         SYSTEM STATUS OVERVIEW";
    cout << "\n==========================================\n";
    
    cout << "\n--- [Waiting Queue] ---\n";
    Node* temp = head;
    if (!temp) {
        cout << "(No other registered learners)\n";
    } else {
        int regPos = 1;
        while (temp != nullptr) {
            cout << regPos++ << ". ID: " << temp->data.id 
                 << " | Name: " << temp->data.name 
                 << " [Status: Waiting]\n";
            temp = temp->next;
        }
    }

    cout << "--- [Active Session (" << count << "/" << capacity << ")] ---\n";
    if (count == 0) {
        cout << "(No learners currently in an active session)\n";
    } else {
        for (int i = 0; i < count; i++) {
            cout << i + 1 << ". ID: " << sessionQueue[i].id 
                 << " | Name: " << sessionQueue[i].name 
                 << " [" << sessionQueue[i].currentTopic << "]\n";
        }
    }
    cout << "==========================================\n";
}

string SessionManagement::getTopicForLearner(string id) {
    for (int i = 0; i < count; i++) {
        if (sessionQueue[i].id == id) {
            return sessionQueue[i].currentTopic; 
        }
    }
    return "None";
}

string SessionManagement::getNameForLearner(string id) {
    for (int i = 0; i < count; i++) {
        if (sessionQueue[i].id == id) {
            return sessionQueue[i].name; 
        }
    }
    return "Unknown";
}
void SessionManagement::completeSessionFlow(string id, int score, int timeTaken) {
    bool found = false;
    int index = -1;

    for (int i = 0; i < count; i++) {
        if (sessionQueue[i].id == id) {
            index = i;
            found = true;
            break;
        }
    }

    if (found) {
        bool isPassed = (score >= 60);
        time_t now = time(0);
        char* dt = ctime(&now); 

        cout << "\n------------------------------------------";
        cout << "\n       QUIZ RESULT";
        cout << "\n------------------------------------------";
        cout << "\nLearner ID: " << id;
        cout << "\nTopic     : " << sessionQueue[index].currentTopic;
        cout << "\nScore     : " << score << "%";
        cout << "\nStatus    : " << (isPassed ? "PASSED" : "FAILED");
        cout << "\nTime Taken: " << timeTaken << " seconds";
        cout << "\nTimestamp : " << dt;
        cout << "------------------------------------------\n";
        
    } else {
        cout << "\nLearner ID " << id << " not found in active session.\n";
    }
}
