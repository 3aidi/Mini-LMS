#include <iostream>
#include "MenuFunctions.h"
#include "InputHandler.h"

using namespace std;

int main() {
    StudentManager manager;
    int choice;
    
    while (true) {
        displayMenu();
        choice = InputHandler::getIntInput("");
        
        switch (choice) {
            case 1:
                addNewStudent(manager);
                break;
            
            case 2:
                deleteStudentById(manager);
                break;
            
            case 3:
                searchStudentById(manager);
                break;
            
            case 4:
                searchStudentByName(manager);
                break;
            
            case 5:
                updateStudentInfo(manager);
                break;
            
            case 6:
                manager.displayAll();
                break;
            case 7:
                cout << "\n--- Sort by Name ---\n";
                manager.sortByName();
                break;
            case 8:
                cout << "\n--- Sort by GPA ---\n";
                manager.sortByGPA();
                break;
            case 9:
                cout << "\nThank you for using Student Management System. Goodbye!\n";
                return 0;
            default:
                cout << "Invalid choice! Please try again.\n";
        }
    }
}
