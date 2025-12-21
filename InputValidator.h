#ifndef INPUT_VALIDATOR_H
#define INPUT_VALIDATOR_H

#include <iostream>
#include <string>
#include "StudentManager.h"  

using namespace std;

class InputValidator {
public:
    InputValidator() = delete;

    static bool isNumeric(const string& input) {
        if (input.empty() ) {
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

    static bool isValidId(const string& id) {    
        if (id.empty() ) {
            cout << "Error: ID cannot be empty!\n";
            return false;
        }
        if(!isNumeric(id)) {
            return false;
        }
        if(StudentManager::searchById(id)) {
            cout << "Error: This ID is reserved and cannot be used!\n";
            return false;
        }
        
        return true;
    }

    static bool isValidGpa(float gpa) {
        if (gpa >= 0.0f && gpa <= 4.0f) return true;
        cout << "Error: GPA must be between 0.0 and 4.0!\n";
        return false;
    }

    static bool isValidAge(int age) {
        if (age > 0 && age < 100) return true;
        cout << "Error: Age must be between 1 and 99!\n";
        return false;
    }

    static bool isValidEmail(const string& email) {
        if (email.empty()) return true;

        size_t atPos = email.find('@');
        if (atPos == string::npos || atPos == 0) {
            cout << "Error: Email must contain '@' at valid position!\n";
            return false;
        }
        
        size_t dotPos = email.find('.', atPos);
        if (dotPos == string::npos || dotPos >= email.length() - 1) {
            cout << "Error: Email must contain '.' after '@'!\n";
            return false;
        }
        
        for (char c : email) {
            if (!isalnum(c) && c != '@' && c != '.' && c != '_' && c != '-') {
                cout << "Error: Email contains invalid characters!\n";
                return false;
            }
        }
        return true;
    }

    static bool isValidName(const string& name) {
        if (name[0] == ' ' || name[0] == '-' || 
            name[name.length()-1] == ' ' || name[name.length()-1] == '-') {
            cout << "Error: Name cannot start or end with spaces or hyphens!\n";
            return false;
        }
        
        int spaces = 0;
        for (char c : name) {
            if (!isalpha(c) && c != ' ' && c != '-') {
                cout << "Error: Name can only contain letters, spaces, and hyphens!\n";
                return false;
            }
            if (c == ' ') {
                spaces++;
                if (spaces > 2) {
                    cout << "Error: Too many consecutive spaces in name!\n";
                    return false;
                }
            } else {
                spaces = 0;
            }
        }
        return true;
    }
};

#endif
