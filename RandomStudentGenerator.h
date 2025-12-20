#ifndef RANDOM_STUDENT_GENERATOR_H
#define RANDOM_STUDENT_GENERATOR_H

#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

class RandomStudentGenerator {
public:
    
    static int randInt(int min, int max) {
        return min + rand() % (max - min + 1);
    }
    
    static float randFloat(float min, float max) {
        return min + (rand() / (float)RAND_MAX) * (max - min);
    }
    
    static string generateId(int num) {
        return "224" + to_string(10000 + num);
    }
    
    static string generateName() {
        string firstNames[] = {"Ahmed", "Mohamed", "Ali", "Hassan", "Ibrahim", "Omar", "Youssef", "Karim",
                              "Fatima", "Aisha", "Noor", "Layla", "Hana", "Dina", "Sama", "Mona",
                              "Amira", "Salma", "Zainab", "Rania", "Mariam", "Heba", "Iman", "Lina"};
        string lastNames[] = {"Ahmed", "Hassan", "Ibrahim", "Mohammed", "Ali", "Omar", "Khalil", "Mansour",
                             "Amin", "Farah", "Rashid", "Samir", "Nasser", "Aziz", "Karim", "Saleh",
                             "Hamza", "Tariq", "Walid", "Adel", "Jamal", "Raouf", "Sabry", "Eldin"};
        return firstNames[rand() % 24] + " " + lastNames[rand() % 24];
    }
    
    static int generateAge() {
        return randInt(18, 30);
    }
    
    static float generateGpa() {
        return randFloat(0.0f, 4.0f);
    }
    
    static string generateEmail(string name) {
        string email = name;
        for (char& c : email) {
            c = tolower(c);
            if (c == ' ') c = '.';
        }
        return email + "@ksiu.edu.eg";
    }
    
    static string generateDept() {
        string depts[] = {"CS", "Engineering", "CE", "Medicine", "Dentistry", "Pharmacy", "Law", "Business", "Arts", "Science"};
        return depts[rand() % 10];
    }
    
    static int generateYear() {
        return randInt(1, 4);
    }
};

#endif
