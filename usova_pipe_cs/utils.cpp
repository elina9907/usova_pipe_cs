#include "utils.h"
#include <fstream>
#include <iostream>

using namespace std;

static ofstream logfile("log.txt", ios::app);

void logAction(const string& text) {
    logfile << text << endl;
}

static string readLine(const string& text) {
    string line;
    cout << text;
    getline(cin>>ws, line);
    return line;
}

int readInt(const string& text, int minValue, int maxValue) {
    int value;
    while (true) {
        cout << text;
        cin >> value;

        if (!cin.fail() && cin.peek() == '\n' && value >= minValue && value <= maxValue) {
            logAction(text + to_string(value));
            return value;
        }

        cin.clear();
        cin.ignore(1000, '\n');
        logAction("Invalid input: " + text);
        cout << "Error, enter a whole number from " << minValue << " to " << maxValue << endl;
    }
}

double readDouble(const string& text) {
    double value;

    while (true) {
        cout << text;
        cin >> value;

        if (!cin.fail() && cin.peek() == '\n' && value > 0 && value < 1000000000) {
            logAction(text + to_string(value));
            return value;
        }

        cin.clear();
        cin.ignore(1000, '\n');
        logAction("Invalid input: " + text);
        cout << "Error, enter a number > 0" << endl;
    }
}


string readName(const string& text) {
    while (true) {
        string name = readLine(text);
        if (!name.empty()) {
            logAction(text + name);
            return name;
        }
        logAction("Invalid input: " + text);
        cout << "Error, the name must not be empty" << endl;
    }
}