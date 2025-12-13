#ifndef STUDENT_MANAGER_H
#define STUDENT_MANAGER_H

#include "student.h"
#include "InputHandler.h"
#include <functional>

using namespace std;

class StudentManager {
private:
    Student* head;  // First student in the list
    
    // Swap two adjacent nodes by relinking (used for sorting)
    void swapNodes(Student* prev, Student* node1) {
        if (!node1 || !node1->next) return;
        
        Student* node2 = node1->next;
        
        // Update previous node or head
        if (prev) {
            prev->next = node2;
        } else {
            head = node2;
        }
        
        // Relink the nodes
        node1->next = node2->next;
        node2->next = node1;
    }

    // Generic bubble sort helper (reduces code duplication)
    void bubbleSort(function<bool(Student*, Student*)> compare, const string& fieldName, const string& order) {
        if (!head || !head->next) {
            cout << "Nothing to sort!\n";
            return;
        }
        
        bool swapped = true;
        while (swapped) {
            swapped = false;
            Student* prev = nullptr;
            Student* current = head;
            
            while (current->next) {
                if (compare(current, current->next)) {
                    swapNodes(prev, current);
                    swapped = true;
                    if (prev) {
                        current = prev->next;
                    } else {
                        current = head;
                    }
                } else {
                    prev = current;
                    current = current->next;
                }
            }
        }
        
        cout << "Sorted by " << fieldName << " (" << order << ")!\n";
    }

public:
    StudentManager() : head(nullptr) {}
    
    // Cleanup: Delete all students when manager is destroyed
    ~StudentManager() {
        while (head) {
            Student* temp = head;
            head = head->next;
            delete temp;
        }
    }
    
    // Add a new student to the beginning (stack push - O(1))
    bool addStudent(int id, string name, int age, float gpa) {
        // Check if ID already exists
        if (searchById(id)) {
            cout << "Error: ID already exists!\n";
            return false;
        }
        
        // Create new student and add to front
        Student* newStudent = new Student(id, name, age, gpa);
        newStudent->next = head;
        head = newStudent;
        
        cout << "Student added successfully!\n";
        return true;
    }
    
    // Delete a student by ID
    bool deleteStudent(int id) {
        // Check if list is empty
        if (!head) {
            cout << "Error: List is empty!\n";
            return false;
        }
        
        // If first student matches, delete it
        if (head->getId() == id) {
            Student* temp = head;
            head = head->next;
            delete temp;
            cout << "Student deleted successfully!\n";
            return true;
        }
        
        // Search for the student in the rest of the list
        Student* current = head;
        while (current->next && current->next->getId() != id) {
            current = current->next;
        }
        
        // If found, delete it
        if (current->next) {
            Student* temp = current->next;
            current->next = temp->next;
            delete temp;
            cout << "Student deleted successfully!\n";
            return true;
        }
        
        cout << "Error: Student not found!\n";
        return false;
    }
    
    // Find a student by their ID
    Student* searchById(int id) {
        Student* current = head;
        while (current) {
            if (current->getId() == id) {
                return current;
            }
            current = current->next;
        }
        return nullptr;  // Not found
    }
    
    // Find a student by their name
    Student* searchByName(string name) {
        Student* current = head;
        while (current) {
            if (current->getName() == name) {
                return current;
            }
            current = current->next;
        }
        return nullptr;  // Not found
    }
    
    // Update student information
    bool updateStudent(int id) {
        Student* student = searchById(id);
        if (!student) {
            cout << "Error: Student not found!\n";
            return false;
        }
        
        // Show update menu
        int choice = InputHandler::getIntInput("\n1. Update Name\n2. Update Age\n3. Update GPA\nChoice: ");
        
        switch (choice) {
            case 1:
                student->setName(InputHandler::getNameInput("New name: "));
                cout << "Updated!\n";
                return true;
            case 2:
                student->setAge(InputHandler::getIntInput("New age: "));
                cout << "Updated!\n";
                return true;
            case 3:
                student->setGpa(InputHandler::getGpaInput("New GPA: "));
                cout << "Updated!\n";
                return true;
            default:
                cout << "Invalid choice!\n";
                return false;
        }
    }
    
    // Display all students in the list
    void displayAll() {
        if (!head) {
            cout << "Error: List is empty!\n";
            return;
        }
        
        cout << "\n========== ALL STUDENTS ==========\n";
        int count = 1;
        Student* current = head;
        
        while (current) {
            cout << "[" << count++ << "] ";
            current->displayInfo();
            current = current->next;
        }
        
        cout << "==================================\n";
    }
    
    // Sort students by name (A-Z or Z-A)
    void sortByName(bool ascending = true) {
        auto cmp = [ascending](Student* a, Student* b) {
            return ascending ? (a->getName() > b->getName()) : (a->getName() < b->getName());
        };
        bubbleSort(cmp, "name", ascending ? "ascending" : "descending");
    }
    
    // Sort students by GPA (highest first or lowest first)
    void sortByGPA(bool descending = true) {
        auto cmp = [descending](Student* a, Student* b) {
            return descending ? (a->getGpa() < b->getGpa()) : (a->getGpa() > b->getGpa());
        };
        bubbleSort(cmp, "GPA", descending ? "descending" : "ascending");
    }

    // Sort students by Age (ascending or descending)
    void sortByAge(bool ascending = true) {
        auto cmp = [ascending](Student* a, Student* b) {
            return ascending ? (a->getAge() > b->getAge()) : (a->getAge() < b->getAge());
        };
        bubbleSort(cmp, "age", ascending ? "ascending" : "descending");
    }

    // Sort students by ID (ascending or descending)
    void sortByID(bool ascending = true) {
        auto cmp = [ascending](Student* a, Student* b) {
            return ascending ? (a->getId() > b->getId()) : (a->getId() < b->getId());
        };
        bubbleSort(cmp, "ID", ascending ? "ascending" : "descending");
    }
    
    // Check if the list is empty
    bool isEmpty() {
        return !head;
    }
};

#endif
