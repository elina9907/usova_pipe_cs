#include "utils.h"
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

static ofstream logfile("log.txt");

void logAction(const string& text) {
    logfile << text << endl;
}
static int nextId = 1;

int getNextId() {
    return nextId++;
}

void setNextId(int value) {
    nextId = value;
}
string readLine(const string& text) {
    string line;
    cout << text;
    if (!getline(cin >> ws, line)) {
        exit(0);
    }
    logAction(line);
    return line;
}

string readName(const string& text) {
    while (true) {
        string name = readLine(text);
        if (!name.empty()) {
            return name;
        }
        cout << "Error, the name must not be empty" << endl;
    }
}

int readInt(const string& text, int minValue, int maxValue) {
    while (true) {
        istringstream in(readLine(text));
        int value;
        if (in >> value && (in >> ws).eof() && value >= minValue && value <= maxValue) {
            return value;
        }
        cout << "Error, enter a number from " << minValue << " to " << maxValue << endl;
    }
}

double readDouble(const string& text) {
    while (true) {
        istringstream in(readLine(text));
        double value;
        if (in >> value && (in >> ws).eof() && value > 0) {
            return value;
        }
        cout << "Error, enter a positive number" << endl;
    }
}