#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include <string>
#include <iostream>
#include "InputValidator.h"

using std::string;
using std::cout;
using std::cin;
using std::getline;
using std::stoi;
using std::stof;

class InputHandler {
private:
    InputHandler() = delete;

public:

    static string getStringInput(const string& prompt) {
        cout << prompt;
        string input;
        getline(cin, input);
        return input;
    }

    static int getIntInput(const string& prompt) {
        while (true) {
            string input = getStringInput(prompt);
            if (InputValidator::isNumeric(input)) return stoi(input);
        }
    }

    static string getIdInput(const string& prompt) {
        while (true) {
            string id = getStringInput(prompt);
            if (InputValidator::isValidId(id)) return id;
        }
    }

    static string getNameInput(const string& prompt) {
        while (true) {
            string input = getStringInput(prompt);
            if (InputValidator::isValidName(input)) return input;
        }
    }

    static float getGpaInput(const string& prompt) {
        while (true) {
            string input = getStringInput(prompt);
            try {
                float gpa = stof(input);
                if (InputValidator::isValidGpa(gpa)) return gpa;
            } catch (...) {
                cout << "Error: Invalid number format! Please enter a decimal number (e.g., 3.75)\n";
            }
        }
    }
    
    static int getAgeInput(const string& prompt) {
        while (true) {
            int age = getIntInput(prompt);
            if (InputValidator::isValidAge(age)) return age;
        }
    }

    static string getOptionalEmailInput(const string& prompt) {
        while (true) {
            string email = getStringInput(prompt + " (press Enter to skip): ");
            if (email.empty() || InputValidator::isValidEmail(email)) return email;
        }
    }
    
    static string getOptionalDepartmentInput(const string& prompt) {
        while(true) {
            string department = getStringInput(prompt + " (press Enter to skip): ");
            if (department.empty() || InputValidator::isValidName(department)) return department;
        }
    }
    

};

#endif
