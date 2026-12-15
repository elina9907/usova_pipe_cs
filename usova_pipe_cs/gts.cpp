#include <fstream>
#include "GTS.h"
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include "Pipe.h"
#include "CS.h"
#include "utils.h"

using namespace std;

template <typename T>
void addItem(unordered_map<int, T>& items) {
    T item;
    cin >> item;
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

template <typename Item, typename P>
using Filter = bool(*)(const Item& item, P param);
bool checkPipeByName(const Pipe& p, string param) {
    return p.nameContains(param);
}
bool checkPipeByRemont(const Pipe& p, bool param) {
    return p.isRemont() == param;
}
bool checkCSByName(const CS& cs, string param) {
    return cs.nameContains(param);
}
bool checkCSByUnused(const CS& cs, pair<int, int> param) {
    return cs.unusedPercent() >= param.first && cs.unusedPercent() <= param.second;
}

template <typename Item, typename P>
set<int> findByFilter(const unordered_map<int, Item>& items, Filter<Item, P> f, P param) {
    set<int> result;
    for (const auto& item : items) {
        if (f(item.second, param)) {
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
        if (!(in >> item) || items.contains(item.getId())) {
            return false;
        }
        items.emplace(item.getId(), item);
    }
    return true;
}
template <typename T>
int maxId(const unordered_map<int, T>& items) {
    int result = 0;
    for (const auto& item : items) {
        if (item.first > result) {
            result = item.first;
        }
    }
    return result;
}

set<int> selectIds(const set<int>& found) {
    set<int> chosen;
    while (true) {
        int id = readInt("Enter an id to select (0 - finish): ", 0, 1000000);
        if (id == 0) {
            break;
        }
        if (!found.contains(id)) {
            cout << "This id is not among the found pipes" << endl;
        }
        else {
            chosen.insert(id);
        }
    }
    return chosen;
}
vector<int> pipesOfCS(const unordered_map<int, Pipe>& pipes, int csId) {
    vector<int> result;
    for (const auto& item : pipes) {
        if (item.second.getInId() == csId || item.second.getOutId() == csId) {
            result.push_back(item.first);
        }
    }
    return result;
}

void printIds(const vector<int>& ids) {
    for (int id : ids) {
        cout << " " << id;
    }
    cout << endl;
}
void GTS::resetNextId() { 
    Pipe::setNextId(maxId(pipes) + 1);
    CS::setNextId(maxId(stations) + 1);
}
bool GTS::linksCorrect(const unordered_map<int, Pipe>& newPipes,
    const unordered_map<int, CS>& newStations) {
    for (const auto& item : newPipes) {
        const Pipe& p = item.second;
        if (!p.isFree() && (!newStations.contains(p.getInId()) || !newStations.contains(p.getOutId()))) {
            return false;
        }
    }
    return true;
}

set<int> GTS::filterPipes() const {
    int choice = readInt("Filter: 1 - by name, 2 - by repair status: ", 1, 2);
    if (choice == 1) {
        string part = readLine("Enter the name (or a part of it): ");
        return findByFilter(pipes, checkPipeByName, part);
    }
    bool status = readInt("Enter 1 - under repair, 0 - in operation: ", 0, 1) == 1;
    return findByFilter(pipes, checkPipeByRemont, status);
}

set<int> GTS::filterCS() const {
    int choice = readInt("Filter: 1 - by name, 2 - by percent of unused shops: ", 1, 2);
    if (choice == 1) {
        string part = readLine("Enter the name (or a part of it): ");
        return findByFilter(stations, checkCSByName, part);
    }
    int minP = readInt("Min percent of unused shops (0-100): ", 0, 100);
    int maxP = readInt("Max percent of unused shops (" + to_string(minP) + "-100): ", minP, 100);
    return findByFilter(stations, checkCSByUnused, make_pair(minP, maxP));
}

void GTS::removePipe(int id) {
    pipes.at(id).disconnect();
    pipes.erase(id);
}
void GTS::addPipe() {
    addItem(pipes);
}
void GTS::addCS() {
    addItem(stations);
}
void GTS::printAll() const {
    if (pipes.empty() && stations.empty()) {
        cout << "There are no objects yet" << endl << endl;
    }
    printItems(pipes);
    printItems(stations);
}
void GTS::editPipe() {
    editItem(pipes);
}
void GTS::editCS() {
    editItem(stations);
}

void GTS::deletePipe() {
    int id = readInt("Enter the id to delete: ", 1, 1000000);
    auto it = pipes.find(id);
    if (it == pipes.end()) {
        cout << "No object with this id" << endl << endl;
        return;
    }
    if (!it->second.isFree()) {
        cout << "Gas flows through this pipe: CS " << it->second.getInId()
            << " -> CS " << it->second.getOutId() << endl;
        if (readInt("Enter 1 - disconnect and delete, 0 - cancel: ", 0, 1) == 0) {
            cout << "Cancelled" << endl << endl;
            return;
        }
    }
    removePipe(id);
    cout << "Deleted" << endl << endl;
}

void GTS::deleteCS() {
    int id = readInt("Enter the id to delete: ", 1, 1000000);
    if (!stations.contains(id)) {
        cout << "No object with this id" << endl << endl;
        return;
    }
    vector<int> linked = pipesOfCS(pipes, id);
    if (!linked.empty()) {
        cout << "Gas flows through the pipes connected to this CS, ids:";
        printIds(linked);
        if (readInt("Enter 1 - disconnect these pipes and delete the CS, 0 - cancel: ", 0, 1) == 0) {
            cout << "Cancelled" << endl << endl;
            return;
        }
        for (int pipeId : linked) {
            pipes.at(pipeId).disconnect();
        }
    }
    stations.erase(id);
    cout << "Deleted" << endl << endl;
}
void GTS::searchPipes() const {
    printFound(pipes, filterPipes());
}
void GTS::searchCS() const {
    printFound(stations, filterCS());
}

void GTS::batchEditPipes() {
    set<int> found = filterPipes();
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
            removePipe(id);
        }
        else {
            pipes.at(id).setRemont(action == 1);
        }
    }
    cout << "Pipes processed: " << ids.size() << endl << endl;
}

void GTS::save() const {
    string fileName = readLine("Enter the file name to save: ");
    ofstream out(fileName);
    if (!out) {
        cout << "Error: could not write the file" << endl << endl;
        return;
    }
    saveItems(out, pipes);
    saveItems(out, stations);
    cout << "Saved" << endl << endl;
}

void GTS::load() {
    string fileName = readLine("Enter the file name to load: ");
    ifstream in(fileName);
    if (!in) {
        cout << "Error: could not open the file" << endl << endl;
        return;
    }
    unordered_map<int, Pipe> newPipes;
    unordered_map<int, CS> newStations;
    if (!loadItems(in, newPipes) || !loadItems(in, newStations)
        || !linksCorrect(newPipes, newStations)) {
        cout << "The data was not loaded (wrong file)" << endl << endl;
        return;
    }
    pipes = newPipes;
    stations = newStations;
    resetNextId();
    cout << "Loaded" << endl << endl;
}

void GTS::connect() {
    if (stations.size() < 2) {
        cout << "At least two CS are needed to build a network" << endl << endl;
        return;
    }
    int startCS = readInt("Enter the id of the entry CS: ", 1, 1000000);
    int endCS = readInt("Enter the id of the exit CS: ", 1, 1000000);
    if (!stations.contains(startCS) || !stations.contains(endCS)) {
        cout << "No CS with this id" << endl << endl;
        return;
    }
    if (startCS == endCS) {
        cout << "The entry and the exit CS must be different" << endl << endl;
        return;
    }
    int diametr = Pipe::readDiameter();

    for (auto& item : pipes) {
        if (item.second.isFree() && item.second.getDiameter() == diametr) {
            item.second.connect(startCS, endCS);
            cout << "Connected with the existing pipe, id = " << item.first << endl << endl;
            return;
        }
    }

    cout << "There is no free pipe with this diameter, creating a new one" << endl;
    Pipe pipe;
    pipe.readWithDiameter(diametr);
    pipe.connect(startCS, endCS);
    pipes.emplace(pipe.getId(), pipe);
    cout << "Created a new pipe and connected, id = " << pipe.getId() << endl << endl;
}

void GTS::disconnect() {
    int id = readInt("Enter the id of the pipe to disconnect: ", 1, 1000000);
    auto it = pipes.find(id);
    if (it == pipes.end()) {
        cout << "No object with this id" << endl << endl;
    }
    else if (it->second.isFree()) {
        cout << "This pipe is not connected" << endl << endl;
    }
    else {
        it->second.disconnect();
        cout << "Disconnected" << endl << endl;
    }
}

bool GTS::topologicalSort(vector<int>& order) const {
    unordered_map<int, vector<int>> graph;
    unordered_map<int, int> inDegree;
    for (const auto& item : stations) {
        inDegree[item.first] = 0;
    }
    for (const auto& item : pipes) {
        const Pipe& p = item.second;
        if (!p.isFree()) {
            graph[p.getInId()].push_back(p.getOutId());
            inDegree[p.getOutId()]++;
        }
    }

    set<int> ready;
    for (const auto& item : inDegree) {
        if (item.second == 0) {
            ready.insert(item.first);
        }
    }

    order.clear();
    while (!ready.empty()) {
        int id = *ready.begin();
        ready.erase(ready.begin());
        order.push_back(id);
        for (int next : graph[id]) {
            inDegree[next]--;
            if (inDegree[next] == 0) {
                ready.insert(next);
            }
        }
    }
    return order.size() == inDegree.size();
}

void GTS::printTopologicalSort() const {
    if (stations.empty()) {
        cout << "There are no CS yet" << endl << endl;
        return;
    }
    vector<int> order;
    if (!topologicalSort(order)) {
        cout << "The network has a cycle, topological sort is impossible" << endl << endl;
        return;
    }
    cout << "Topological order of CS:";
    printIds(order);
    cout << endl;
}
