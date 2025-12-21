#include <iostream>
#include <cstdlib>
#include <ctime>
#include "MenuFunctions.h"
#include "InputHandler.h"

using namespace std;

int main() {
    StudentManager manager;
    manager.loadFromCSV("students.csv");
    // Seed the C RNG once per program run for consistent randomness
    srand(static_cast<unsigned int>(time(0)));
    
    int choice;
    
    while (true) {
        displayMenu();
        choice = InputHandler::getIntInput("");
        
        switch (choice) {
            case 1:
                addNewStudent(manager);
                manager.saveToCSV("students.csv");
                break;
            case 2:
                deleteStudentById(manager);
                manager.saveToCSV("students.csv");
                break;
            case 3:
                searchStudentById(manager);
                break;
            case 4:
                searchStudentByName(manager);
                break;
            case 5:
                updateStudentInfo(manager);
                manager.saveToCSV("students.csv");
                break;
            case 6:
                manager.displayAll();
                break;
            case 7:
                advancedSort(manager);
                break;
            case 8:
                filterStudents(manager);
                break;
            case 9:
                generateRandomStudents(manager);
                manager.saveToCSV("students.csv");
                break;
            case 10:
                manager.saveToCSV("students.csv");
                cout << "\nThank you for using Student Management System. Goodbye!\n";
                return 0;
            default:
                cout << "Invalid choice! Please try again.\n";
        }
    }
}
