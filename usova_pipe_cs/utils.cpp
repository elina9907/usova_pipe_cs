#include "utils.h"
#include <cstdlib>
#include <fstream>
#include <io.h>
#include <iostream>
#include <sstream>

using namespace std;
static ofstream logfile("log.txt");

static const bool inputRedirected = !_isatty(_fileno(stdin));

void logAction(const string& text) {
    logfile << text << endl;
}

static int& nextId() {
    static int value = 1;
    return value;
}

int getNextId() {
    return nextId()++;
}

void setNextId(int value) {
    nextId() = value;
}

string readLine(const string& text) {
    while (true) {
        string line;
        cout << text;
        getline(cin >> ws, line);
       if (inputRedirected) {
            cout << line << endl;   
        }
       logAction(line);

       if (line.find_first_not_of(" \t") != string::npos) {
            return line;
        }

        cout << "Error, the name must not be empty" << endl;
    }
}

int readInt(const string& text, int minValue, int maxValue) {
    while (true) {
        istringstream in(readLine(text));
        int value;

        if (in >> value && (in >> ws).eof() &&//почему считаю цифры через readline и для чего проверка
            value >= minValue && value <= maxValue) {
            return value;
        }

        cout << "Error, enter a number from "
            << minValue << " to " << maxValue << endl;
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