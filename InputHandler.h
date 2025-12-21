#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include <string>
#include <iostream>
#include <cmath>
#include <stdexcept>
#include "InputValidator.h"

using namespace std;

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
            string  id = getStringInput(prompt);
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
            float gpa = (float) getIntInput(prompt);
            if (InputValidator::isValidGpa(gpa)) return gpa;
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
