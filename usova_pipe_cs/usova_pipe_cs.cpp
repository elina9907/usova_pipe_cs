#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>
#include "Pipe.h"
#include "CS.h"
#include "utils.h"
using namespace std;
//!! нужно чтобы логирование выводилось в консоль тоже
//написать весь код нужно по новому госту 
int nextId = 1;   //!!не должна быть глобальной

void addPipe(map<int, Pipe>& pipes) {
    Pipe pipe(nextId++);
    pipe.read();
    pipes[pipe.getId()] = pipe;
    cout << "Pipe added, id = " << pipe.getId() << endl << endl;
    logAction("Pipe added, id=" + to_string(pipe.getId()));
}

void addCS(map<int, CS>& stations) {
    CS cs(nextId++);
    cs.read();
    stations[cs.getId()] = cs;
    cout << "CS added, id = " << cs.getId() << endl << endl;
    logAction("CS added, id=" + to_string(cs.getId()));
}

void printAll(const map<int, Pipe>& pipes, const map<int, CS>& stations) {
    logAction("View all objects");
    if (pipes.empty() && stations.empty()) {
        cout << "There are no objects yet" << endl << endl;
    }
    for (const auto& item : pipes) {
        item.second.print();
    }
    for (const auto& item : stations) {
        item.second.print();
    }
}

void editPipe(map<int, Pipe>& pipes) {///!!должно быть anordered map
    int id = readInt("Enter the pipe id: ", 1, 1000000);
    if (pipes.count(id) == 0) {//!!!странная функция которой 17 лет нужно делать по новому госту
        cout << "No pipe with this id" << endl << endl;
        return;
    }
    pipes[id].edit();///!! почему здесь [] а не круглые 
    cout << endl;
}

void editCS(map<int, CS>& stations) {
    int id = readInt("Enter the CS id: ", 1, 1000000);
    if (stations.count(id) == 0) {
        cout << "No CS with this id" << endl << endl;
        return;
    }
    stations[id].edit();
    cout << endl;
}

void deletePipe(map<int, Pipe>& pipes) {
    int id = readInt("Enter the pipe id to delete: ", 1, 1000000);
    if (pipes.erase(id) > 0) {
        cout << "Deleted" << endl << endl;
        logAction("Pipe deleted, id=" + to_string(id));
    }
    else {
        cout << "No pipe with this id" << endl << endl;
    }
}

void deleteCS(map<int, CS>& stations) {
    int id = readInt("Enter the CS id to delete: ", 1, 1000000);
    if (stations.erase(id) > 0) {
        cout << "Deleted" << endl << endl;
        logAction("CS deleted, id=" + to_string(id));
    }
    else {
        cout << "No CS with this id" << endl << endl;
    }
}

vector<int> filterPipes(const map<int, Pipe>& pipes) {
    vector<int> ids;
    int choice = readInt("Filter: 1 - by name, 2 - by repair status: ", 1, 2);

    if (choice == 1) {
        string part = readName("Enter the name (or a part of it): ");
        for (const auto& item : pipes) {
            if (item.second.getName().find(part) != string::npos) {//!!!
                ids.push_back(item.first);
            }
        }
    }
    else {
        bool status = readInt("Enter 1 - under repair, 0 - in operation: ", 0, 1) == 1;
        for (const auto& item : pipes) {
            if (item.second.isRemont() == status) {
                ids.push_back(item.first);
            }
        }
    }
    return ids;
}

void searchPipes(const map<int, Pipe>& pipes) {
    vector<int> found = filterPipes(pipes);
    logAction("Pipes found: " + to_string(found.size()));
    if (found.empty()) {
        cout << "Nothing found" << endl << endl;
    }
    for (int id : found) {
        pipes.at(id).print();//!почему здесь () а не квадратные 
    }
}

void searchCS(const map<int, CS>& stations) {
    int choice = readInt("Filter: 1 - by name, 2 - by percent of unused shops: ", 1, 2);
    vector<int> found;

    if (choice == 1) {
        string part = readName("Enter the name (or a part of it): ");
        for (const auto& item : stations) {
            if (item.second.getName().find(part) != string::npos) {
                found.push_back(item.first);
            }
        }
    }
    else {
        int minP = readInt("Min percent of unused shops (0-100): ", 0, 100);
        int maxP = readInt("Max percent of unused shops (" + to_string(minP) + "-100): ", minP, 100);
        for (const auto& item : stations) {
            double p = item.second.unusedPercent();
            if (p >= minP && p <= maxP) {
                found.push_back(item.first);
            }
        }
    }

    logAction("CS found: " + to_string(found.size()));
    if (found.empty()) {
        cout << "Nothing found" << endl << endl;
    }
    for (int id : found) {
        stations.at(id).print();
    }
}


vector<int> selectIds(const vector<int>& found) {
    vector<int> chosen;
    while (true) {
        int id = readInt("Enter an id to select (0 - finish): ", 0, 1000000);
        if (id == 0) {
            break;
        }
        if (find(found.begin(), found.end(), id) == found.end()) {//!!!!не правильно нужно через template
            cout << "This id is not among the found pipes" << endl;
        }
        else if (find(chosen.begin(), chosen.end(), id) == chosen.end()) {
            chosen.push_back(id);
        }
    }
    return chosen;
}

void batchEditPipes(map<int, Pipe>& pipes) {
    vector<int> found = filterPipes(pipes);
    logAction("Batch edit: pipes found: " + to_string(found.size()));
    if (found.empty()) {
        cout << "Nothing found" << endl << endl;
        return;
    }
    for (int id : found) {
        pipes.at(id).print();
    }

    int mode = readInt("1 - edit all found, 2 - choose which ones to edit: ", 1, 2);
    vector<int> ids;
    if (mode == 1) {
        ids = found;
    }
    else {
        ids = selectIds(found);
    }
    if (ids.empty()) {
        cout << "Nothing selected" << endl << endl;
        return;
    }

    int action = readInt("Enter 1 - send to repair, 0 - remove from repair, 2 - delete: ", 0, 2);
    for (int id : ids) {
        if (action == 2) {
            pipes.erase(id);
        }
        else {
            pipes[id].setRemont(action == 1);
        }
        logAction("Batch: pipe id=" + to_string(id) + ", action=" + to_string(action));
    }
    cout << "Pipes processed: " << ids.size() << endl << endl;
}


void save(const map<int, Pipe>& pipes, const map<int, CS>& stations) {
    string fileName = readName("Enter the file name to save: ");
    ofstream out(fileName);
    if (!out) {
        cout << "Error: could not write the file" << endl << endl;
        logAction("Save error: " + fileName);
        return;
    }

    out << pipes.size() << endl;
    for (const auto& item : pipes) {
        item.second.save(out);
    }
    out << stations.size() << endl;
    for (const auto& item : stations) {
        item.second.save(out);
    }
    cout << "Saved" << endl << endl;
    logAction("Saved to " + fileName);
}

void load(map<int, Pipe>& pipes, map<int, CS>& stations) {
    string fileName = readName("Enter the file name to load: ");
    ifstream in(fileName);
    if (!in) {
        cout << "Error: could not open the file" << endl << endl;
        logAction("Load error: " + fileName);
        return;
    }

    map<int, Pipe> newPipes;
    map<int, CS> newStations;
    bool nomistake = true;
    int count = 0;

    in >> count;
    in.ignore(1000, '\n');
    for (int i = 0; nomistake && i < count; i++) {
        Pipe pipe;
        nomistake = pipe.load(in) && newPipes.count(pipe.getId()) == 0;
        newPipes[pipe.getId()] = pipe;
    }

    in >> count;
    in.ignore(1000, '\n');
    for (int i = 0; nomistake && i < count; i++) {
        CS cs;
        nomistake = cs.load(in) && newStations.count(cs.getId()) == 0 && newPipes.count(cs.getId()) == 0;
        newStations[cs.getId()] = cs;
    }

    if (!nomistake || in.fail()) {
        cout << "The data was not loaded (wrong file)" << endl << endl;
        logAction("Load error: wrong file " + fileName);
        return;
    }

    pipes = newPipes;
    stations = newStations;

    nextId = 1;
    if (!pipes.empty()) {
        nextId = max(nextId, (*pipes.rbegin()).first + 1);
    }
    if (!stations.empty()) {
        nextId = max(nextId, (*stations.rbegin()).first + 1);
    }
    cout << "Loaded" << endl << endl;
    logAction("Loaded from " + fileName);
}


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
    map<int, Pipe> pipes;
    map<int, CS> stations;

    logAction("Program started");

    while (true) {
        printMenu();

        switch (readInt("Choose one: ", 0, 12)) {
        case 1: 
            addPipe(pipes); 
            break;
        case 2:  
            addCS(stations); 
            break;
        case 3: 
            printAll(pipes, stations);
            break;
        case 4:  
            editPipe(pipes); 
            break;
        case 5: 
            editCS(stations); 
            break;
        case 6: 
            deletePipe(pipes); 
            break;
        case 7: 
            deleteCS(stations);
            break;
        case 8: 
            searchPipes(pipes); 
            break;
        case 9:  
            searchCS(stations);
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
            logAction("Program finished");
            return 0;
        }
    }
}