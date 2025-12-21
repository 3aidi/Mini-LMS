#ifndef STUDENT_MANAGER_H
#define STUDENT_MANAGER_H

#include "student.h"
#include "InputHandler.h"
#include <functional>
#include <fstream>
#include <iomanip>
#include <vector>
#include <cctype>

using namespace std;

class StudentManager {
private:
    Student* head;
    
    void swapNodes(Student* prev, Student* node1) {
        if (!node1 || !node1->next) return;
        
        Student* node2 = node1->next;
        
        // Update previous node or head
        if (prev) {
            prev->next = node2;
        } else {
            head = node2;
        }
        
        node1->next = node2->next;
        node2->next = node1;
    }



public:
    StudentManager() : head(nullptr) {}
    
    ~StudentManager() {
        while (head) {
            Student* temp = head;
            head = head->next;
            delete temp;
        }
    }
    
    bool addStudent(string id, string name, int age, float gpa) {
        // Check if ID already exists
        if (searchById(id)) {
            cout << "Error: ID already exists!\n";
            return false;
        }
        
        // Create new student and add to front
        Student* newStudent = new Student(id, name, age, gpa);
        newStudent->next = head;
        head = newStudent;
        
        return true;
    }
    
    bool deleteStudent(string id) {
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
    
    Student* searchById(string id) {
        Student* current = head;
        while (current) {
            if (current->getId() == id) {
                return current;
            }
            current = current->next;
        }
        return nullptr;  
    }
    
    void searchByNamePartial(string partial) {
        for (char& c : partial) c = tolower(c);
        
        Student* current = head;
        vector<Student*> results;
        
        while (current) {
            string fullName = current->getName();
            for (char& c : fullName) c = tolower(c);
            
            if (fullName.find(partial) != string::npos) {
                results.push_back(current);
            }
            current = current->next;
        }
        
        if (results.empty()) {
            cout << "\nNo students found with '" << partial << "' in their name.\n";
            return;
        }
        
        cout << "\n========== SEARCH RESULTS ==========\n";
        cout << "Found " << results.size() << " student(s):\n";
        for (Student* s : results) {
            s->displayInfo();
        }
        cout << "===================================\n";
    }
    
    bool updateStudent(string id) {
        Student* student = searchById(id);
        if (!student) {
            cout << "Error: Student not found!\n";
            return false;
        }
        
        int choice = InputHandler::getIntInput("\n1. Update Name\n2. Update Age\n3. Update GPA\n4. Update Email\n5. Update Department\n6. Update Year of Study\nChoice: ");
        
        switch (choice) {
            case 1:
                student->setName(InputHandler::getNameInput("New name: "));
                cout << "Updated!\n";
                return true;
            case 2:
                student->setAge(InputHandler::getAgeInput("New age: "));
                cout << "Updated!\n";
                return true;
            case 3:
                student->setGpa(InputHandler::getGpaInput("New GPA: "));
                cout << "Updated!\n";
                return true;
            case 4: {
                string email = InputHandler::getOptionalEmailInput("New email");
                student->setEmail(email);
                cout << "Updated!\n";
                return true;
            }
            case 5: {
                string dept = InputHandler::getOptionalDepartmentInput("New department");
                student->setDepartment(dept);
                cout << "Updated!\n";
                return true;
            }
            case 6: {
                int year = InputHandler::getOptionalYearInput("New year of study");
                student->setYearOfStudy(year);
                cout << "Updated!\n";
                return true;
            }
            default:
                cout << "Invalid choice!\n";
                return false;
        }
    }
    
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
    
    // Sort students by name (A-Z when ascending is true, Z-A when false)
    void sortByName(bool ascending = true) {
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
                bool needSwap = false;
                
                if (ascending) {
                    // For A-Z order: swap if current name is greater than next name
                    if (current->getName() > current->next->getName()) {
                        needSwap = true;
                    }
                } else {
                    // For Z-A order: swap if current name is less than next name
                    if (current->getName() < current->next->getName()) {
                        needSwap = true;
                    }
                }
                
                if (needSwap) {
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
        
        cout << "Sorted by name (" << (ascending ? "ascending" : "descending") << ")!\n";
    }
    
    // Sort students by GPA (highest first when descending is true, lowest first when false)
    void sortByGPA(bool descending = true) {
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
                bool needSwap = false;
                
                if (descending) {
                    // For highest to lowest: swap if current GPA is less than next GPA
                    if (current->getGpa() < current->next->getGpa()) {
                        needSwap = true;
                    }
                } else {
                    // For lowest to highest: swap if current GPA is greater than next GPA
                    if (current->getGpa() > current->next->getGpa()) {
                        needSwap = true;
                    }
                }
                
                if (needSwap) {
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
        
        cout << "Sorted by GPA (" << (descending ? "descending" : "ascending") << ")!\n";
    }

    // Sort students by age (youngest to oldest when ascending is true, oldest to youngest when false)
    void sortByAge(bool ascending = true) {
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
                bool needSwap = false;
                
                if (ascending) {
                    // For youngest to oldest: swap if current age is greater than next age
                    if (current->getAge() > current->next->getAge()) {
                        needSwap = true;
                    }
                } else {
                    // For oldest to youngest: swap if current age is less than next age
                    if (current->getAge() < current->next->getAge()) {
                        needSwap = true;
                    }
                }
                
                if (needSwap) {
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
        
        cout << "Sorted by age (" << (ascending ? "ascending" : "descending") << ")!\n";
    }

    // Sort students by ID (alphabetical/lexical order when ascending is true)
    void sortByID(bool ascending = true) {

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
                bool needSwap = false;
                
                if (ascending) {
                    // For alphabetical order: swap if current ID is greater than next ID
                    if (current->getId() > current->next->getId()) {
                        needSwap = true;
                    }
                } else {
                    // For reverse order: swap if current ID is less than next ID
                    if (current->getId() < current->next->getId()) {
                        needSwap = true;
                    }
                }
                
                if (needSwap) {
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
        
        cout << "Sorted by ID (" << (ascending ? "ascending" : "descending") << ")!\n";
    }
    
    bool isEmpty() {
        return !head;
    }
    
    void loadFromCSV(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            return;
        }
        
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            
            try {
                size_t pos1 = line.find(',');
                size_t pos2 = line.find(',', pos1 + 1);
                size_t pos3 = line.find(',', pos2 + 1);
                
                if (pos1 == string::npos || pos2 == string::npos || pos3 == string::npos) {
                    continue;
                }
                
                string id = line.substr(0, pos1);
                string name = line.substr(pos1 + 1, pos2 - pos1 - 1);
                int age = stoi(line.substr(pos2 + 1, pos3 - pos2 - 1));
                
                size_t pos4 = line.find(',', pos3 + 1);
                string gpaStr = (pos4 != string::npos) ? line.substr(pos3 + 1, pos4 - pos3 - 1) : line.substr(pos3 + 1);
                float gpa = stof(gpaStr);
                
                Student* newStudent = new Student(id, name, age, gpa);
                
                if (pos4 != string::npos) {
                    size_t pos5 = line.find(',', pos4 + 1);
                    string email = (pos5 != string::npos) ? line.substr(pos4 + 1, pos5 - pos4 - 1) : line.substr(pos4 + 1);
                    if (!email.empty()) newStudent->setEmail(email);
                    
                    if (pos5 != string::npos) {
                        size_t pos6 = line.find(',', pos5 + 1);
                        string dept = (pos6 != string::npos) ? line.substr(pos5 + 1, pos6 - pos5 - 1) : line.substr(pos5 + 1);
                        if (!dept.empty()) newStudent->setDepartment(dept);
                        
                        if (pos6 != string::npos) {
                            string yearStr = line.substr(pos6 + 1);
                            if (!yearStr.empty()) {
                                int year = stoi(yearStr);
                                if (year > 0) newStudent->setYearOfStudy(year);
                            }
                        }
                    }
                }
                
                if (!searchById(id)) {
                    newStudent->next = head;
                    head = newStudent;
                } else {
                    delete newStudent;
                }
            } catch (...) {
                continue;
            }
        }
        
        file.close();
    }
    
    void saveToCSV(const string& filename) {
        ofstream file(filename);
        if (!file.is_open()) {
            return;
        }
        
        Student* current = head;
        while (current) {
            file << current->getId() << ","
                 << current->getName() << ","
                 << current->getAge() << ","
                 << fixed << setprecision(2) << current->getGpa() << ","
                 << current->getEmail() << ","
                 << current->getDepartment() << ","
                 << current->getYearOfStudy() << "\n";
            current = current->next;
        }
        
        file.close();
    }

    void filterByGpaRange(float minGpa, float maxGpa) {
        if (!head) {
            cout << "Error: List is empty!\n";
            return;
        }

        vector<Student*> results;
        Student* current = head;

        while (current) {
            if (current->getGpa() >= minGpa && current->getGpa() <= maxGpa) {
                results.push_back(current);
            }
            current = current->next;
        }

        if (results.empty()) {
            cout << "\nNo students found with GPA between " << fixed << setprecision(2) 
                 << minGpa << " and " << maxGpa << ".\n";
            return;
        }

        cout << "\n========== FILTER RESULTS (GPA: " << minGpa << " - " << maxGpa << ") ==========\n";
        cout << "Found " << results.size() << " student(s):\n";
        for (Student* s : results) {
            s->displayInfo();
        }
        cout << "====================================\n";
    }

    void filterByMinGpa(float minGpa) {
        if (!head) {
            cout << "Error: List is empty!\n";
            return;
        }

        vector<Student*> results;
        Student* current = head;

        while (current) {
            if (current->getGpa() >= minGpa) {
                results.push_back(current);
            }
            current = current->next;
        }

        if (results.empty()) {
            cout << "\nNo students found with GPA >= " << fixed << setprecision(2) << minGpa << ".\n";
            return;
        }

        cout << "\n========== FILTER RESULTS (GPA >= " << minGpa << ") ==========\n";
        cout << "Found " << results.size() << " student(s):\n";
        for (Student* s : results) {
            s->displayInfo();
        }
        cout << "====================================\n";
    }

    void filterByMaxGpa(float maxGpa) {
        if (!head) {
            cout << "Error: List is empty!\n";
            return;
        }

        vector<Student*> results;
        Student* current = head;

        while (current) {
            if (current->getGpa() <= maxGpa) {
                results.push_back(current);
            }
            current = current->next;
        }

        if (results.empty()) {
            cout << "\nNo students found with GPA <= " << fixed << setprecision(2) << maxGpa << ".\n";
            return;
        }

        cout << "\n========== FILTER RESULTS (GPA <= " << maxGpa << ") ==========\n";
        cout << "Found " << results.size() << " student(s):\n";
        for (Student* s : results) {
            s->displayInfo();
        }
        cout << "====================================\n";
    }

    void filterByAgeRange(int minAge, int maxAge) {
        if (!head) {
            cout << "Error: List is empty!\n";
            return;
        }

        vector<Student*> results;
        Student* current = head;

        while (current) {
            if (current->getAge() >= minAge && current->getAge() <= maxAge) {
                results.push_back(current);
            }
            current = current->next;
        }

        if (results.empty()) {
            cout << "\nNo students found with age between " << minAge << " and " << maxAge << ".\n";
            return;
        }

        cout << "\n========== FILTER RESULTS (Age: " << minAge << " - " << maxAge << ") ==========\n";
        cout << "Found " << results.size() << " student(s):\n";
        for (Student* s : results) {
            s->displayInfo();
        }
        cout << "====================================\n";
    }

    void filterByMinAge(int minAge) {
        if (!head) {
            cout << "Error: List is empty!\n";
            return;
        }

        vector<Student*> results;
        Student* current = head;

        while (current) {
            if (current->getAge() >= minAge) {
                results.push_back(current);
            }
            current = current->next;
        }

        if (results.empty()) {
            cout << "\nNo students found with age >= " << minAge << ".\n";
            return;
        }

        cout << "\n========== FILTER RESULTS (Age >= " << minAge << ") ==========\n";
        cout << "Found " << results.size() << " student(s):\n";
        for (Student* s : results) {
            s->displayInfo();
        }
        cout << "====================================\n";
    }

    void filterByMaxAge(int maxAge) {
        if (!head) {
            cout << "Error: List is empty!\n";
            return;
        }

        vector<Student*> results;
        Student* current = head;

        while (current) {
            if (current->getAge() <= maxAge) {
                results.push_back(current);
            }
            current = current->next;
        }

        if (results.empty()) {
            cout << "\nNo students found with age <= " << maxAge << ".\n";
            return;
        }

        cout << "\n========== FILTER RESULTS (Age <= " << maxAge << ") ==========\n";
        cout << "Found " << results.size() << " student(s):\n";
        for (Student* s : results) {
            s->displayInfo();
        }
        cout << "====================================\n";
    }
};

#endif
