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

    // Get float input with validation
    static float getFloatInput(const string& prompt) {
        while (true) {
            cout << prompt;
            string input;
            getline(cin, input);
            
            try {
                float value = stof(input);
                return value;
            } catch (...) {
                cout << "Error: Invalid number!" << endl;
            }
        }
    }
};

#endif
