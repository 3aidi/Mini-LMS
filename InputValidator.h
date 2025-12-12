#ifndef INPUT_VALIDATOR_H
#define INPUT_VALIDATOR_H

#include <string>
#include <iostream>
#include <cctype>

using namespace std;

class InputValidator {
public:
    InputValidator() = delete;

    // Check if string is not empty
    static bool isValidString(const string& input) {
        if (input.empty()) {
            cout << "Error: Input cannot be empty!\n";
            return false;
        }
        return true;
    }

    // Check if string contains only digits
    static bool isNumeric(const string& input) {
        if (input.empty()) {
            cout << "Error: Input cannot be empty!\n";
            return false;
        }
        for (char c : input) {
            if (!isdigit(c)) {
                cout << "Error: Input must be numeric!\n";
                return false;
            }
        }
        return true;
    }

    // Validate GPA is between 0.0 and 4.0
    static bool isValidGpa(float gpa) {
        if (gpa >= 0.0f && gpa <= 4.0f) {
            return true;
        }
        cout << "Error: GPA must be between 0.0 and 4.0!\n";
        return false;
    }

    // Validate age is reasonable
    static bool isValidAge(int age) {
        if (age > 0 && age < 100) {
            return true;
        }
        cout << "Error: Age must be between 1 and 99!\n";
        return false;
    }
};

#endif
