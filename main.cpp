    #include <iostream>
    #include <fstream>
    #include "include/Task1.hpp"
    #include "include/Task2.hpp"
    #include "include/Task3.hpp"
    #include "include/Task4.hpp"

    using namespace std;

    class PLAPS_System {
    private:
        SessionManagement task1;
        ActivityNavigation task2;
        ActivityLogging task3;
        AtRiskManager task4;

    public:
        PLAPS_System() : task1(10), task3(10), task4(10)  {
        }

        void Menu() {
            int choice;
            do {
                cout << "\n------- PLAPS System Menu -------\n";
                cout << "1. Learner & Session Management\n";
                cout << "2. Activity & Session Flow\n";
                cout << "3. Activity and Performance History\n";
                cout << "4. At-Risk Learner Priority and Recommendation Engine\n";
                cout << "0. Exit\n";
                cout << "Selection: ";
                
                if (!(cin >> choice)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    choice = -1;
                }

                switch(choice) {
                    case 1:
                        task1.handleTask1Menu();
                        break;
                    case 2:
                        task2.handleTask2Menu(task1,task3);
                        break;
                    case 3:
                        task3.handleTask3Menu();
                        break;
                    case 4:
                        task4.handleTask4Menu();
                        break;
                    case 0:
                        cout << "Exit System." << endl;
                        break;
                    default:
                        cout << "Invalid selection. Please try again." << endl;
                        break;
                }
            } while (choice != 0);
        }
    };

    int main() {
        PLAPS_System system;
        system.Menu();
        return 0;
    }
