#ifndef INPUT_VALIDATOR_H
#define INPUT_VALIDATOR_H

#include <string>
#include <iostream>
#include <cctype>

using namespace std;

class InputValidator {
public:
    InputValidator() = delete;

    

    static bool isValidId(const string& id) {
        if (id.empty() || id.length() > 20) {
            if (id.empty()) cout << "Error: ID cannot be empty!\n";
            else cout << "Error: ID is too long (max 20 digits)!\n";
            return false;
        }
        for (char c : id) {
            if (!isdigit(c)) {
                cout << "Error: ID must contain only numbers!\n";
                return false;
            }
        }
        return true;
    }

    static bool isNumeric(const string& input) {
        if (input.empty() || input.length() > 10) {
            if (input.empty()) cout << "Error: Input cannot be empty!\n";
            else cout << "Error: Number is too long (max 10 digits)!\n";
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
        if (email.length() > 100) {
            cout << "Error: Email is too long (max 100 characters)!\n";
            return false;
        }
        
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

    static bool isValidYear(int year) {
        if (year == 0 || (year >= 1 && year <= 7)) return true;
        cout << "Error: Year of study must be between 1 and 7!\n";
        return false;
    }

    static bool isValidName(const string& name) {
        if (name.empty() || name.length() > 100) {
            if (name.empty()) cout << "Error: Name cannot be empty!\n";
            else cout << "Error: Name is too long (max 100 characters)!\n";
            return false;
        }
        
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

    static bool isValidDecimal(const string& input) {
        if (input.empty() || input.length() > 15) {
            if (input.empty()) cout << "Error: Input cannot be empty!\n";
            else cout << "Error: Number is too long!\n";
            return false;
        }
        
        bool hasDecimal = false;
        bool hasDigit = false;
        int i = 0;
        
        if (input[0] == '-') i = 1;
        
        for (; i < (int)input.length(); i++) {
            char c = input[i];
            if (isdigit(c)) {
                hasDigit = true;
            } else if (c == '.' && !hasDecimal) {
                hasDecimal = true;
            } else {
                cout << "Error: Input must be a valid decimal number (e.g., 3.75)!\n";
                return false;
            }
        }
        
        if (!hasDigit) {
            cout << "Error: Input must contain at least one digit!\n";
            return false;
        }
        return true;
    }
};

#endif
