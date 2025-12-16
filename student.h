#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

const int MAX_GRADES = 5;

class Student {
private:
    string id;
    string name;
    int age;
    float gpa;
    float grades[MAX_GRADES]{};
    int gradeCount;
    string email;
    string department;
    int yearOfStudy;
    Student* next;
    
    friend class StudentManager;

public:
    
    Student() : id(""), name(""), age(0), gpa(0.0f), gradeCount(0), 
                email(""), department(""), yearOfStudy(0), next(nullptr) {}
    
    Student(const string& i, const string& n, int a, float g) 
        : id(i), name(n), age(a), gpa(g), gradeCount(0), 
          email(""), department(""), yearOfStudy(0), next(nullptr) {}
    
    string getId() const { return id; }
    string getName() const { return name; }
    int getAge() const { return age; }
    float getGpa() const { return gpa; }
    int getGradeCount() const { return gradeCount; }
    float getGrade(int index) const { 
        if (index >= 0 && index < gradeCount) return grades[index]; 
        return 0.0f;
    }
    string getEmail() const { return email; }
    string getDepartment() const { return department; }
    int getYearOfStudy() const { return yearOfStudy; }
    
    void setId(const string& i) { id = i; }
    void setName(const string& n) { name = n; }
    void setAge(int a) { age = a; }
    void setGpa(float g) { gpa = g; }
    void setGradeCount(int gc) { gradeCount = (gc < 0) ? 0 : (gc > MAX_GRADES ? MAX_GRADES : gc); }
    void setGrade(int index, float g) {
        if (index >= 0 && index < MAX_GRADES)
            grades[index] = g;
    }
    void setEmail(const string& e) { email = e; }
    void setDepartment(const string& d) { department = d; }
    void setYearOfStudy(int y) { 
        if (y >= 1 && y <= 7) yearOfStudy = y; 
    }
    
    void displayInfo() const {
        cout << "\n========================================" << endl;
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << fixed << setprecision(2);
        cout << "GPA: " << gpa << endl;
        
        if (!email.empty()) cout << "Email: " << email << endl;
        if (!department.empty()) cout << "Department: " << department << endl;
        if (yearOfStudy > 0) cout << "Year of Study: " << yearOfStudy << endl;
        
        if (gradeCount > 0) {
            cout << setprecision(1);
            cout << "Grades: ";
            for (int i = 0; i < gradeCount; i++) {
                cout << grades[i];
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
