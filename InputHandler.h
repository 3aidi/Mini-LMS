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

    static string getNameInput(const string& prompt) {
        while (true) {
            string input = getStringInput(prompt);
            if (InputValidator::isValidName(input)) return input;
        }
    }

    static int getIntInput(const string& prompt) {
        while (true) {
            string input = getStringInput(prompt);
            if (InputValidator::isNumeric(input)) {
                try {
                    return stoi(input);
                } catch (const out_of_range&) {
                    cout << "Error: Number is out of valid range!\n";
                } catch (const invalid_argument&) {
                    cout << "Error: Invalid integer format!\n";
                }
            }
        }
    }
    
    static string getIdInput(const string& prompt) {
        while (true) {
            string  id = getStringInput(prompt);
            if (InputValidator::isValidId(id)) return id;
        }
    }

    static float getFloatInput(const string& prompt) {
        while (true) {
            string input = getStringInput(prompt);
            if (!InputValidator::isValidDecimal(input)) continue;
            
            try {
                float value = stof(input);
                if (isnan(value) || isinf(value)) {
                    cout << "Error: Number results in invalid float value!\n";
                    continue;
                }
                return value;
            } catch (const out_of_range&) {
                cout << "Error: Number is out of valid range!\n";
            } catch (const invalid_argument&) {
                cout << "Error: Invalid number format!\n";
            }
        }
    }

    static float getGpaInput(const string& prompt) {
        while (true) {
            float gpa = getFloatInput(prompt);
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
            string input = getStringInput(prompt + " (press Enter to skip): ");
            if (input.empty() || InputValidator::isValidEmail(input)) return input;
        }
    }
    
    static string getOptionalDepartmentInput(const string& prompt) {
        string input = getStringInput(prompt + " (press Enter to skip): ");
        if (input.length() > 50) {
            cout << "Warning: Department name truncated to 50 characters.\n";
            return input.substr(0, 50);
        }
        return input;
    }
    
    static int getOptionalYearInput(const string& prompt) {
        while (true) {
            string input = getStringInput(prompt + " (1-7, or 0 to skip): ");
            if (input.empty() || input == "0") return 0;
            
            if (InputValidator::isNumeric(input)) {
                try {
                    int year = stoi(input);
                    if (InputValidator::isValidYear(year)) return year;
                } catch (const out_of_range&) {
                    cout << "Error: Number out of range!\n";
                } catch (const invalid_argument&) {
                    cout << "Error: Invalid number!\n";
                }
            }
        }
    }
};

#endif
