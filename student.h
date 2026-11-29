#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <string>
#include <iomanip>

using std::string;
using std::cout;
using std::endl;
using std::setprecision;
using std::fixed;

class Student {
private:
    string id;
    string name;
    int age;
    float gpa;
    string email;
    string department;
    Student* next;

    friend class StudentManager;

public:

    Student(const string& i, const string& n, int a, float g)
        : id(i), name(n), age(a), gpa(g),
          email(""), department(""), next(nullptr) {}

    string getId() const { return id; }
    string getName() const { return name; }
    int getAge() const { return age; }
    float getGpa() const { return gpa; }
    string getEmail() const { return email; }
    string getDepartment() const { return department; }

    void setName(const string& n) { name = n; }
    void setAge(int a) { age = a; }
    void setGpa(float g) { gpa = g; }
    void setEmail(const string& e) { email = e; }
    void setDepartment(const string& d) { department = d; }

    void displayInfo() const {
        cout << "\n========================================" << endl;
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << fixed << setprecision(2);
        cout << "GPA: " << gpa << endl;

        if (!email.empty()) cout << "Email: " << email << endl;
        if (!department.empty()) cout << "Department: " << department << endl;

        cout << "========================================\n" << endl;
    }
};

#endif
