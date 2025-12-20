#ifndef MENU_FUNCTIONS_H
#define MENU_FUNCTIONS_H

#include "StudentManager.h"
#include "InputHandler.h"
#include "RandomStudentGenerator.h"
#include <cstdlib>
#include <ctime>

using namespace std;

void displayMenu() {
    cout << "\n===== STUDENT MANAGEMENT SYSTEM =====" << endl;
    cout << "1. Add New Student" << endl;
    cout << "2. Delete Student by ID" << endl;
    cout << "3. Search Student by ID" << endl;
    cout << "4. Search Student by Name" << endl;
    cout << "5. Update Student Information" << endl;
    cout << "6. Display All Students" << endl;
    cout << "7. Advanced Sort" << endl;
    cout << "8. Generate Random Students (Testing)" << endl;
    cout << "9. Exit" << endl;
    cout << "=====================================" << endl;
    cout << "Enter your choice: ";
}

void addNewStudent(StudentManager& manager) {
    cout << "\n--- Add New Student ---\n";
    
    string id;
    bool idExists = true;
    while (idExists) {
        id = InputHandler::getIdInput("Enter Student ID: ");
        if (manager.searchById(id)) {
            cout << "Error: ID already exists! Please try a different ID.\n";
            idExists = true;
        } else {
            idExists = false;
        }
    }
    
    string name = InputHandler::getNameInput("Enter Student Name: ");
    int age = InputHandler::getAgeInput("Enter Student Age: ");
    float gpa = InputHandler::getGpaInput("Enter Student GPA: ");
    
    bool success = manager.addStudent(id, name, age, gpa);
    
    if (success) {
        cout << "\n--- Optional Fields ---\n";
        string email = InputHandler::getOptionalEmailInput("Enter Email");
        string dept = InputHandler::getOptionalDepartmentInput("Enter Department");
        int year = InputHandler::getOptionalYearInput("Enter Year of Study");
        
        Student* student = manager.searchById(id);
        if (student) {
            if (!email.empty()) student->setEmail(email);
            if (!dept.empty()) student->setDepartment(dept);
            if (year > 0) student->setYearOfStudy(year);
        }
    }
}

void deleteStudentById(StudentManager& manager) {
    cout << "\n--- Delete Student ---" << endl;
    if (manager.isEmpty()) {
        cout << "Error: List is empty!" << endl;
        return;
    }
    
    string id = InputHandler::getIdInput("Enter Student ID to delete: ");
    manager.deleteStudent(id);
}

void searchStudentById(StudentManager& manager) {
    cout << "\n--- Search Student by ID ---" << endl;
    string id = InputHandler::getIdInput("Enter Student ID: ");
    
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
    string id = InputHandler::getIdInput("Enter Student ID: ");
    manager.updateStudent(id);
}

void advancedSort(StudentManager& manager) {
    cout << "\n===== SORT OPTIONS =====" << endl;
    cout << "1. Sort by Name" << endl;
    cout << "2. Sort by GPA" << endl;
    cout << "3. Sort by Age" << endl;
    cout << "4. Sort by ID" << endl;
    cout << "========================" << endl;
    
    int field = InputHandler::getIntInput("Choose field to sort by: ");
    
    cout << "\n1. Ascending  2. Descending\n";
    int order = InputHandler::getIntInput("Choose sort order: ");
    
    bool ascending = (order == 1);
    
    switch (field) {
        case 1:
            manager.sortByName(ascending);
            break;
        case 2:
            manager.sortByGPA(!ascending);  
            break;
        case 3:
            manager.sortByAge(ascending);
            break;
        case 4:
            manager.sortByID(ascending);
            break;
        default:
            cout << "Invalid choice!\n";
    }
}

void generateRandomStudents(StudentManager& manager) {
    cout << "\n--- Generate Random Students ---\n";
    
    int count = InputHandler::getIntInput("How many students? (1-100): ");
    
    if (count < 1 || count > 100) {
        cout << "Error: Enter 1-100!\n";
        return;
    }
    
    int added = 0;
    
    for (int i = 0; i < count; i++) {
        string id = RandomStudentGenerator::generateId(i);
        if (manager.searchById(id)) continue;
        
        string name = RandomStudentGenerator::generateName();
        int age = RandomStudentGenerator::generateAge();
        float gpa = RandomStudentGenerator::generateGpa();
        
        if (manager.addStudent(id, name, age, gpa)) {
            Student* s = manager.searchById(id);
            if (s) {
                s->setEmail(RandomStudentGenerator::generateEmail(name));
                s->setDepartment(RandomStudentGenerator::generateDept());
                s->setYearOfStudy(RandomStudentGenerator::generateYear());
            }
            added++;
        }
    }
    
    cout << "\nGenerated " << added << " students!\n";
}

#endif
