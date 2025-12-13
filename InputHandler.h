#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include <string>
#include <iostream>
#include "InputValidator.h"

using namespace std;

class InputHandler {
private:
    InputHandler() = delete;

public:
    // Get string input
    static string getStringInput(const string& prompt) {
        cout << prompt;
        string input;
        getline(cin, input);
        return input;
    }

    // Get name input with validation (letters, spaces, hyphens only)
    static string getNameInput(const string& prompt) {
        while (true) {
            cout << prompt;
            string input;
            getline(cin, input);
            
            if (InputValidator::isValidName(input)) {
                return input;
            }
        }
    }

    // Get integer input with validation
    static int getIntInput(const string& prompt) {
        while (true) {
            cout << prompt;
            string input;
            getline(cin, input);
            
            if (InputValidator::isNumeric(input)) {
                return stoi(input);
            }
        }
    }

    // Get float input with validation (format and range)
    static float getFloatInput(const string& prompt) {
        while (true) {
            cout << prompt;
            string input;
            getline(cin, input);
            
            if (!InputValidator::isValidDecimal(input)) {
                continue;  // Validator prints error, try again
            }
            
            try {
                float value = stof(input);
                return value;
            } catch (...) {
                cout << "Error: Number out of range!\n";
            }
        }
    }

    // Get GPA input with validation (format 0.0-4.0)
    static float getGpaInput(const string& prompt) {
        while (true) {
            float gpa = getFloatInput(prompt);
            
            if (InputValidator::isValidGpa(gpa)) {
                return gpa;
            }
        }
    }
};

#endif
