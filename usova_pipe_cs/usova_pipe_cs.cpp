#include <iostream>
#include "GTS.h"
#include "utils.h"



void printMenu() {
    cout << "Menu" << endl;
    cout << "1. Add a pipe" << endl;
    cout << "2. Add CS" << endl;
    cout << "3. View all objects" << endl;
    cout << "4. Edit a pipe" << endl;
    cout << "5. Edit a CS" << endl;
    cout << "6. Delete a pipe" << endl;
    cout << "7. Delete a CS" << endl;
    cout << "8. Search pipes" << endl;
    cout << "9. Search CS" << endl;
    cout << "10. Batch edit pipes" << endl;
    cout << "11. Save" << endl;
    cout << "12. Load" << endl;
    cout << "0. Exit" << endl;
}

int main() {
    unordered_map<int, Pipe> pipes;
    unordered_map<int, CS> stations;

    while (true) {
        printMenu();

        switch (readInt("Choose one: ", 0, 12)) {
        case 1:
            addItem(pipes);
            break;

        case 2:
            addItem(stations);
            break;

        case 3:
            printAll(pipes, stations);
            break;

        case 4:
            editItem(pipes);
            break;

        case 5:
            editItem(stations);
            break;

        case 6:
            deleteItem(pipes);
            break;

        case 7:
            deleteItem(stations);
            break;

        case 8:
            printFound(pipes, filterPipes(pipes));
            break;

        case 9:
            printFound(stations, filterCS(stations));
            break;

        case 10:
            batchEditPipes(pipes);
            break;

        case 11:
            save(pipes, stations);
            break;

        case 12:
            load(pipes, stations);
            break;

        case 0:
            return 0;
        }
    }
}