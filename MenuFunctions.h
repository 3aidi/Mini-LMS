#ifndef MENU_FUNCTIONS_H
#define MENU_FUNCTIONS_H

#include "StudentManager.h"
#include "InputHandler.h"
#include "RandomStudentGenerator.h"

using std::string;
using std::cout;
using std::endl;
using std::sort;
using std::greater;

void displayMenu() {
    cout << "\n===== STUDENT MANAGEMENT SYSTEM =====" << endl;
    cout << "1. Add New Student" << endl;
    cout << "2. Delete Student by ID" << endl;
    cout << "3. Search Student by ID" << endl;
    cout << "4. Search Student by Name" << endl;
    cout << "5. Update Student Information" << endl;
    cout << "6. Display All Students" << endl;
    cout << "7. Advanced Sort" << endl;
    cout << "8. Filter Students" << endl;
    cout << "9. Generate Random Students" << endl;
    cout << "10. Exit" << endl;
    cout << "=====================================" << endl;
    cout << "Enter your choice: ";
}

void addNewStudent(StudentManager& manager) {
    cout << "\n--- Add New Student ---\n";
    
    string id;
    while (true) {
        id = InputHandler::getIdInput("Enter Student ID: ");
        if (manager.searchById(id)) {
            cout << "Error: This ID is already in use!\n";
            continue;
        }
        break;
    }
    
    string name = InputHandler::getNameInput("Enter Student Name: ");
    int age = InputHandler::getAgeInput("Enter Student Age: ");
    float gpa = InputHandler::getGpaInput("Enter Student GPA: ");

    manager.addStudent(id, name, age, gpa);
    
    cout << "\n--- Optional Fields ---\n";
    string email = InputHandler::getOptionalEmailInput("Enter Email");
    string dept = InputHandler::getOptionalDepartmentInput("Enter Department");
        
    Student* student = manager.searchById(id);
    student->setEmail(email);
    student->setDepartment(dept);
    cout << "\nStudent added successfully!\n";
   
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
    string name = InputHandler::getNameInput("Enter name (exact or partial): "); 
    manager.searchByNamePartial(name);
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
    cout << "5. Back to Main Menu" << endl;
    cout << "========================" << endl;
    
    int field = InputHandler::getIntInput("Choose field to sort by: ");
    
    if (field == 5) {
        cout << "Returning to main menu...\n";
        return;
    }
    
    if (field < 1 || field > 4) {
        cout << "Invalid choice!\n";
        return;
    }
    
    cout << "\n1. Ascending  2. Descending  3. Cancel\n";
    int order = InputHandler::getIntInput("Choose sort order: ");
    
    if (order == 3) {
        cout << "Sort cancelled.\n";
        return;
    }
    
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
    }
}

void generateRandomStudents(StudentManager& manager) {
    cout << "\n--- Generate Random Students ---\n";
    
    int count = InputHandler::getIntInput("How many students? : ");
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
                s->setEmail(RandomStudentGenerator::generateEmail(name , id));
                s->setDepartment(RandomStudentGenerator::generateDept());
            }
            added++;
        }
    }
    
    cout << "\nGenerated " << added << " students!\n";
}

void filterStudents(StudentManager& manager) {
    cout << "\n===== FILTER OPTIONS =====" << endl;
    cout << "1. Filter by GPA Range" << endl;
    cout << "2. Filter by Minimum GPA" << endl;
    cout << "3. Filter by Maximum GPA" << endl;
    cout << "4. Filter by Age Range" << endl;
    cout << "5. Filter by Minimum Age" << endl;
    cout << "6. Filter by Maximum Age" << endl;
    cout << "7. Back to Main Menu" << endl;
    cout << "=========================" << endl;
    
    int choice = InputHandler::getIntInput("Choose filter option: ");
    
    if (choice == 7) {
        cout << "Returning to main menu...\n";
        return;
    }
    
    switch (choice) {
        case 1: {
            float minGpa = InputHandler::getGpaInput("Enter minimum GPA: ");
            float maxGpa = InputHandler::getGpaInput("Enter maximum GPA: ");
            
            if (minGpa > maxGpa) {
                cout << "Error: Minimum GPA cannot be greater than maximum GPA!\n";
                break;
            }
            
            manager.filterByGpaRange(minGpa, maxGpa);
            break;
        }
        case 2: {
            float minGpa = InputHandler::getGpaInput("Enter minimum GPA: ");
            manager.filterByMinGpa(minGpa);
            break;
        }
        case 3: {
            float maxGpa = InputHandler::getGpaInput("Enter maximum GPA: ");
            manager.filterByMaxGpa(maxGpa);
            break;
        }
        case 4: {
            int minAge = InputHandler::getAgeInput("Enter minimum age: ");
            int maxAge = InputHandler::getAgeInput("Enter maximum age: ");
            
            if (minAge > maxAge) {
                cout << "Error: Minimum age cannot be greater than maximum age!\n";
                break;
            }
            
            manager.filterByAgeRange(minAge, maxAge);
            break;
        }
        case 5: {
            int minAge = InputHandler::getAgeInput("Enter minimum age: ");
            manager.filterByMinAge(minAge);
            break;
        }
        case 6: {
            int maxAge = InputHandler::getAgeInput("Enter maximum age: ");
            manager.filterByMaxAge(maxAge);
            break;
        }
        default:
            cout << "Invalid choice!\n";
    }
}

#endif
