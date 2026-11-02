#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <unordered_map>
#include "Pipe.h"
#include "CS.h"
#include "utils.h"

using namespace std;

template <typename T>
void addItem(unordered_map<int, T>& items) {
    T item;
    item.read();
    items.emplace(item.getId(), item);
    cout << "Added, id = " << item.getId() << endl << endl;
}

template <typename T>
void editItem(unordered_map<int, T>& items) {
    int id = readInt("Enter the id: ", 1, 1000000);
    auto it = items.find(id);
    if (it == items.end()) {
        cout << "No object with this id" << endl << endl;
        return;
    }
    it->second.edit();
    cout << endl;
}

template <typename T>
void deleteItem(unordered_map<int, T>& items) {
    int id = readInt("Enter the id to delete: ", 1, 1000000);
    if (items.erase(id) > 0) {
        cout << "Deleted" << endl << endl;
    }
    else {
        cout << "No object with this id" << endl << endl;
    }
}

template <typename T>
void printItems(const unordered_map<int, T>& items) {
    for (const auto& item : items) {
        cout << item.second;
    }
}

template <typename T>
void printFound(const unordered_map<int, T>& items, const set<int>& found) {
    if (found.empty()) {
        cout << "Nothing found" << endl << endl;
    }
    for (int id : found) {
        cout << items.at(id);
    }
}
template <typename T, typename Pred>
set<int> findByFilter(const unordered_map<int, T>& items, Pred pred) {
    set<int> result;
    for (const auto& item : items) {
        if (pred(item.second)) {
            result.insert(item.first);
        }
    }
    return result;
}

template <typename T>
void saveItems(ofstream& out, const unordered_map<int, T>& items) {
    out << items.size() << endl;
    for (const auto& item : items) {
        out << item.second;
    }
}

template <typename T>
bool loadItems(ifstream& in, unordered_map<int, T>& items) {
    int count = 0;
    in >> count;
    if (in.fail() || count < 0) {
        return false;
    }
    in.ignore(1000, '\n');
    items.clear();
    for (int i = 0; i < count; i++) {
        T item;
        if (!(in >> item) || items.count(item.getId()) > 0) {
            return false;
        }
        items.emplace(item.getId(), item);
    }
    return true;
}

void resetNextId(const unordered_map<int, Pipe>& pipes, const unordered_map<int, CS>& stations) {
    int maxId = 0;
    for (const auto& item : pipes) {
        if (item.first > maxId) {
            maxId = item.first;
        }
    }
    for (const auto& item : stations) {
        if (item.first > maxId) {
            maxId = item.first;
        }
    }
    setNextId(maxId + 1);
}


void addPipe(unordered_map<int, Pipe>& pipes) {
    addItem(pipes);
}

void addCS(unordered_map<int, CS>& stations) {
    addItem(stations);
}

void printAll(const unordered_map<int, Pipe>& pipes, const unordered_map<int, CS>& stations) {
    if (pipes.empty() && stations.empty()) {
        cout << "There are no objects yet" << endl << endl;
    }
    printItems(pipes);
    printItems(stations);
}

void editPipe(unordered_map<int, Pipe>& pipes) {
    editItem(pipes);
}

void editCS(unordered_map<int, CS>& stations) {
    editItem(stations);
}

void deletePipe(unordered_map<int, Pipe>& pipes) {
    deleteItem(pipes);
}

void deleteCS(unordered_map<int, CS>& stations) {
    deleteItem(stations);
}


set<int> filterPipes(const unordered_map<int, Pipe>& pipes) {
    int choice = readInt("Filter: 1 - by name, 2 - by repair status: ", 1, 2);

    if (choice == 1) {
        string part = readName("Enter the name (or a part of it): ");
        return findByFilter(pipes, [&](const Pipe& p) {
            return p.nameContains(part);
            });
    }
    bool status = readInt("Enter 1 - under repair, 0 - in operation: ", 0, 1) == 1;
    return findByFilter(pipes, [&](const Pipe& p) {
        return p.isRemont() == status;
        });
}

set<int> filterCS(const unordered_map<int, CS>& stations) {
    int choice = readInt("Filter: 1 - by name, 2 - by percent of unused shops: ", 1, 2);

    if (choice == 1) {
        string part = readName("Enter the name (or a part of it): ");
        return findByFilter(stations, [&](const CS& cs) {
            return cs.nameContains(part);
            });
    }
    int minP = readInt("Min percent of unused shops (0-100): ", 0, 100);
    int maxP = readInt("Max percent of unused shops (" + to_string(minP) + "-100): ", minP, 100);
    return findByFilter(stations, [&](const CS& cs) {
        return cs.unusedPercent() >= minP && cs.unusedPercent() <= maxP;
        });
}

void searchPipes(const unordered_map<int, Pipe>& pipes) {
    printFound(pipes, filterPipes(pipes));
}

void searchCS(const unordered_map<int, CS>& stations) {
    printFound(stations, filterCS(stations));
}


set<int> selectIds(const set<int>& found) {
    set<int> chosen;
    while (true) {
        int id = readInt("Enter an id to select (0 - finish): ", 0, 1000000);
        if (id == 0) {
            break;
        }
        if (found.count(id) == 0) {
            cout << "This id is not among the found pipes" << endl;
        }
        else {
            chosen.insert(id);
        }
    }
    return chosen;
}

void batchEditPipes(unordered_map<int, Pipe>& pipes) {
    set<int> found = filterPipes(pipes);
    if (found.empty()) {
        cout << "Nothing found" << endl << endl;
        return;
    }
    printFound(pipes, found);

    int mode = readInt("1 - edit all found, 2 - choose which ones to edit: ", 1, 2);
    set<int> ids = (mode == 1) ? found : selectIds(found);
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
            pipes.at(id).setRemont(action == 1);
        }
    }
    cout << "Pipes processed: " << ids.size() << endl << endl;
}


void save(const unordered_map<int, Pipe>& pipes, const unordered_map<int, CS>& stations) {
    string fileName = readName("Enter the file name to save: ");
    ofstream out(fileName);
    if (!out) {
        cout << "Error: could not write the file" << endl << endl;
        return;
    }
    saveItems(out, pipes);
    saveItems(out, stations);
    cout << "Saved" << endl << endl;
}

void load(unordered_map<int, Pipe>& pipes, unordered_map<int, CS>& stations) {
    string fileName = readName("Enter the file name to load: ");
    ifstream in(fileName);
    if (!in) {
        cout << "Error: could not open the file" << endl << endl;
        return;
    }

    unordered_map<int, Pipe> newPipes;
    unordered_map<int, CS> newStations;
    if (!loadItems(in, newPipes) || !loadItems(in, newStations)) {
        cout << "The data was not loaded (wrong file)" << endl << endl;
        return;
    }

    pipes = newPipes;
    stations = newStations;
    resetNextId(pipes, stations);
    cout << "Loaded" << endl << endl;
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
    unordered_map<int, Pipe> pipes;
    unordered_map<int, CS> stations;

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
            return 0;
        }
    }
}