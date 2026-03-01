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

void SessionManagement::registerLearner(string id, string name) {
    Node* newNode = new Node();
    newNode->data.id = id;
    newNode->data.name = name;
    newNode->next = head;
    head = newNode;
    
    cout << "[" << id << "] " << name << " registered.\n";
}

void SessionManagement::handleTask1Menu() {
    int task1Choice;
    string id, name;
    
    do {
        cout << "\n==============================\n";
        cout << "   LEARNER MANAGEMENT SYSTEM  \n";
        cout << "==============================\n";
        cout << "1. Register New Learner\n";
        cout << "2. Join Active Session\n";
        cout << "3. Exit Session\n";
        cout << "4. View Lists & Queue\n";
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
                cout << "Enter Student ID to Join: "; cin >> id;
                joinSession(id); 
                break;
            case 3:
                exitSession(); 
                break;
            case 4:
                displayAll();
                break;
            case 0:
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (task1Choice != 0);
}

void SessionManagement::joinSession(string id) { 
    if (count >= capacity) {
        cout << "The session queue is full!\n";
        return;
    }

    Node* current = head;
    bool found = false;
    while (current != nullptr) {
        if (current->data.id == id) {
            found = true;
            
            int topicChoice = 0;
            string selectedTopic;

            while (topicChoice < 1 || topicChoice > 4) {
                cout << "\nID Validated: " << current->data.name << endl;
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

            rear++; 
            sessionQueue[rear] = current->data;
            sessionQueue[rear].currentTopic = selectedTopic;
            count++;
            
            cout << "[" << id << "] added to queue for " << selectedTopic << ".\n";
            break;
        }
        current = current->next;
    }
    if (!found) cout << "Student ID [" << id << "] not found.\n";
}

void SessionManagement::exitSession() {
    if (count == 0) {
        cout << "No learners currently in the queue.\n";
        return;
    }

    string idToExit;
    cout << "Enter Student ID to Exit: ";
    cin >> idToExit;

    if (sessionQueue[0].id == idToExit) {
        cout << "[" << sessionQueue[0].name << "] has left the queue.\n";
        
        // Linear Queue Shifting
        for (int i = 0; i < count - 1; i++) {
            sessionQueue[i] = sessionQueue[i + 1];
        }
        rear--; 
        count--;
    } else {
        cout << "ID [" << idToExit << "] is not at the front of the queue.\n";
    }
}

void SessionManagement::displayAll() {
    cout << "\n--- [Registered Learners] ---\n";
    Node* temp = head;
    if (!temp) cout << "(No students registered yet)\n";
    while (temp != nullptr) {
        cout << "ID: " << temp->data.id << " | Name: " << temp->data.name << endl;
        temp = temp->next;
    }

    cout << "\n--- [Active Session Queue] ---\n";
    if (count == 0) cout << "(Queue is empty)\n";
    for (int i = 0; i < count; i++) {
        cout << i + 1 << ". " << sessionQueue[i].id << " [" << sessionQueue[i].currentTopic << "]\n";
    }
}


string SessionManagement::getTopicForLearner(string id) {
    if (count > 0 && sessionQueue[0].id == id) {
        return sessionQueue[0].currentTopic; 
    }
    return "None";
}

string SessionManagement::getNameForLearner(string id) {
    if (count > 0 && sessionQueue[0].id == id) {
        return sessionQueue[0].name; 
    }
    return "Unknown";
}

void SessionManagement::completeSessionFlow(string id, int score) {
    if (count > 0 && sessionQueue[0].id == id) {
        // Shifting Logic
        for (int i = 0; i < count - 1; i++) {
            sessionQueue[i] = sessionQueue[i + 1];
        }
        rear--;
        count--;
        
        cout << "[" << id << "] Session Completed.\n";
    }
}