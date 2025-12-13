#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

const int MAX_GRADES = 5;

class Student {
private:
    int id;
    string name;
    int age;
    float gpa;
    float grades[MAX_GRADES]{};  // zero-initialized
    int gradeCount;
    
    friend class StudentManager;  // Allow StudentManager to access private members

public:
    Student* next;
    
    Student() : id(0), name(""), age(0), gpa(0.0f), gradeCount(0), next(nullptr) {}
    
    Student(int i, string n, int a, float g) 
        : id(i), name(n), age(a), gpa(g), gradeCount(0), next(nullptr) {}
    
    // Getters
    int getId() const { return id; }
    string getName() const { return name; }
    int getAge() const { return age; }
    float getGpa() const { return gpa; }
    int getGradeCount() const { return gradeCount; }
    float getGrade(int index) const { 
        if (index >= 0 && index < gradeCount) 
            return grades[index]; 
        return 0.0f;
    }
    
    // Setters
    void setId(int i) { id = i; }
    void setName(string n) { name = n; }
    void setAge(int a) { age = a; }
    void setGpa(float g) { gpa = g; }
    void setGradeCount(int gc) { gradeCount = (gc < 0) ? 0 : (gc > MAX_GRADES ? MAX_GRADES : gc); }
    void setGrade(int index, float g) {
        if (index >= 0 && index < MAX_GRADES)
            grades[index] = g;
    }
    
    void displayInfo() const {
        cout << "\n========================================" << endl;
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "GPA: " << fixed << setprecision(2) << gpa << endl;
        
        if (gradeCount > 0) {
            cout << "Grades: ";
            for (int i = 0; i < gradeCount; i++) {
                cout << fixed << setprecision(1) << grades[i];
                if (i < gradeCount - 1) cout << ", ";
            }
            cout << endl;
        }
        cout << "========================================\n" << endl;
    }
    
    bool addGrade(float g) {
        if (gradeCount < MAX_GRADES) {
            grades[gradeCount++] = g;
            return true;
        }
        cout << "Maximum grades reached!\n";
        return false;
    }
};

#endif
