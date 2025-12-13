#ifndef STUDENT_MANAGER_H
#define STUDENT_MANAGER_H

#include "student.h"
#include "InputHandler.h"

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
        cout << "\n1. Update Name  2. Update Age  3. Update GPA\nChoice: ";
        int choice;
        cin >> choice;
        cin.ignore();
        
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
        if (!head || !head->next) {
            cout << "Nothing to sort!\n";
            return;
        }
        
        // Bubble sort: keep swapping until sorted
        bool swapped = true;
        while (swapped) {
            swapped = false;
            Student* prev = nullptr;
            Student* current = head;
            
            while (current->next) {
                // If ascending: current > next, swap. If descending: current < next, swap
                bool shouldSwap = ascending ? 
                    (current->getName() > current->next->getName()) :
                    (current->getName() < current->next->getName());
                
                if (shouldSwap) {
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
        
        string order = ascending ? "ascending" : "descending";
        cout << "Sorted by name (" << order << ")!\n";
    }
    
    // Sort students by GPA (highest first or lowest first)
    void sortByGPA(bool descending = true) {
        if (!head || !head->next) {
            cout << "Nothing to sort!\n";
            return;
        }
        
        // Bubble sort: keep swapping until sorted
        bool swapped = true;
        while (swapped) {
            swapped = false;
            Student* prev = nullptr;
            Student* current = head;
            
            while (current->next) {
                // If descending: current < next, swap. If ascending: current > next, swap
                bool shouldSwap = descending ? 
                    (current->getGpa() < current->next->getGpa()) :
                    (current->getGpa() > current->next->getGpa());
                
                if (shouldSwap) {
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
        
        string order = descending ? "descending" : "ascending";
        cout << "Sorted by GPA (" << order << ")!\n";
    }

    // Sort students by Age (ascending or descending)
    void sortByAge(bool ascending = true) {
        if (!head || !head->next) {
            cout << "Nothing to sort!\n";
            return;
        }
        
        // Bubble sort: keep swapping until sorted
        bool swapped = true;
        while (swapped) {
            swapped = false;
            Student* prev = nullptr;
            Student* current = head;
            
            while (current->next) {
                // If ascending: current > next, swap. If descending: current < next, swap
                bool shouldSwap = ascending ? 
                    (current->getAge() > current->next->getAge()) :
                    (current->getAge() < current->next->getAge());
                
                if (shouldSwap) {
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
        
        string order = ascending ? "ascending" : "descending";
        cout << "Sorted by age (" << order << ")!\n";
    }

    // Sort students by ID (ascending or descending)
    void sortByID(bool ascending = true) {
        if (!head || !head->next) {
            cout << "Nothing to sort!\n";
            return;
        }
        
        // Bubble sort: keep swapping until sorted
        bool swapped = true;
        while (swapped) {
            swapped = false;
            Student* prev = nullptr;
            Student* current = head;
            
            while (current->next) {
                // If ascending: current > next, swap. If descending: current < next, swap
                bool shouldSwap = ascending ? 
                    (current->getId() > current->next->getId()) :
                    (current->getId() < current->next->getId());
                
                if (shouldSwap) {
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
        
        string order = ascending ? "ascending" : "descending";
        cout << "Sorted by ID (" << order << ")!\n";
    }
    
    // Check if the list is empty
    bool isEmpty() {
        return !head;
    }
};

#endif
