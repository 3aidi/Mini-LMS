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

    // Validate name: letters, spaces, and hyphens only
    static bool isValidName(const string& name) {
        if (name.empty()) {
            cout << "Error: Name cannot be empty!\n";
            return false;
        }
        
        for (char c : name) {
            // Allow letters (A-Z, a-z), spaces, and hyphens
            if (!isalpha(c) && c != ' ' && c != '-') {
                cout << "Error: Name can only contain letters, spaces, and hyphens!\n";
                return false;
            }
        }
        return true;
    }

    // Validate decimal format (for GPA and similar floats)
    static bool isValidDecimal(const string& input) {
        if (input.empty()) {
            cout << "Error: Input cannot be empty!\n";
            return false;
        }
        
        bool hasDecimal = false;
        for (size_t i = 0; i < input.length(); i++) {
            char c = input[i];
            
            // First char can be optional negative sign
            if (i == 0 && c == '-') continue;
            
            // Digits are always OK
            if (isdigit(c)) continue;
            
            // Only one decimal point allowed
            if (c == '.' && !hasDecimal) {
                hasDecimal = true;
                continue;
            }
            
            // Invalid character
            cout << "Error: Input must be a valid decimal number (e.g., 3.75)!\n";
            return false;
        }
        
        return true;
    }
};

#endif
