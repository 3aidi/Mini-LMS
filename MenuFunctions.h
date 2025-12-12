#ifndef MENU_FUNCTIONS_H
#define MENU_FUNCTIONS_H

#include "StudentManager.h"
#include "InputHandler.h"

using namespace std;

void displayMenu() {
    cout << "\n===== STUDENT MANAGEMENT SYSTEM =====" << endl;
    cout << "1. Add New Student" << endl;
    cout << "2. Delete Student by ID" << endl;
    cout << "3. Search Student by ID" << endl;
    cout << "4. Search Student by Name" << endl;
    cout << "5. Update Student Information" << endl;
    cout << "6. Display All Students" << endl;
    cout << "7. Sort Students by Name" << endl;
    cout << "8. Sort Students by GPA" << endl;
    cout << "9. Exit" << endl;
    cout << "=====================================" << endl;
    cout << "Enter your choice: ";
}

void addNewStudent(StudentManager& manager) {
    cout << "\n--- Add New Student ---" << endl;
    int id = InputHandler::getIntInput("Enter Student ID: ");
    string name = InputHandler::getStringInput("Enter Student Name: ");
    int age = InputHandler::getIntInput("Enter Student Age: ");
    float gpa = InputHandler::getFloatInput("Enter Student GPA: ");
    
    manager.addStudent(id, name, age, gpa);
}

void deleteStudentById(StudentManager& manager) {
    cout << "\n--- Delete Student ---" << endl;
    if (manager.isEmpty()) {
        cout << "Error: List is empty!" << endl;
        return;
    }
    
    int id = InputHandler::getIntInput("Enter Student ID to delete: ");
    manager.deleteStudent(id);
}

void searchStudentById(StudentManager& manager) {
    cout << "\n--- Search Student by ID ---" << endl;
    int id = InputHandler::getIntInput("Enter Student ID: ");
    
    Student* student = manager.searchById(id);
    if (student != nullptr) {
        student->displayInfo();
    } else {
        cout << "Error: Student with ID " << id << " not found!" << endl;
    }
}

void searchStudentByName(StudentManager& manager) {
    cout << "\n--- Search Student by Name ---" << endl;
    string name = InputHandler::getStringInput("Enter Student Name: ");
    
    Student* student = manager.searchByName(name);
    if (student != nullptr) {
        student->displayInfo();
    } else {
        cout << "Error: Student with name '" << name << "' not found!" << endl;
    }
}

void updateStudentInfo(StudentManager& manager) {
    cout << "\n--- Update Student ---" << endl;
    int id = InputHandler::getIntInput("Enter Student ID: ");
    manager.updateStudent(id);
}

#endif
