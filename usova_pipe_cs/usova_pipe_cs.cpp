#include <fstream>
#include <iostream>
#include <string>
#include <algorithm>
#include <map>
#include <vector>

using namespace std;

struct Pipe {
    int id;
    string name;
    double len;
    int diametr;
    bool remont;
};

struct CS {
    int id;
    string name;
    int shopcount;
    int workShopcount;
    int stationClass;
};

ofstream logfile("log.txt", ios::app);
void logAction(const string& text) {
    logfile << text << endl;
}
int nextId = 1;
bool novalue() {
    while (cin.peek() == ' ' || cin.peek() == '\t') {
        cin.get();
    }
    return cin.peek() == '\n';
}

int readInt(const string& text, int minValue = 0, int maxValue = 12) {
    int value = 0;
    while (true) {
        cout << text;
        cin >> value;
        bool isCorrect = !cin.fail() && novalue() && value >= minValue && value <= maxValue;
        if (isCorrect) {
            logAction(text + to_string(value));
            return value;
        }

        cin.clear();
        cin.ignore(1000, '\n');
        logAction("Invalid input: " + text);
        cout << "Error, enter a whole number from " << minValue << " to " << maxValue << endl;
    }
}

double readDouble(const string& text)
{
    double value = 0;
    while (true) {
        cout << text;
        cin >> value;

        bool isCorrect = !cin.fail() && novalue() && value > 0;
        if (isCorrect) {
            logAction(text + to_string(value));
            return value;
        }

        cin.clear();
        cin.ignore(1000, '\n');
        logAction("Invalid input: " + text);
        cout << "Error, enter a number > 0\n";
    }
}

string readName(const string& text) {
    string name;
    while (true) {
        cout << text;
        getline(cin >> ws, name);
        if (name != "") {
            logAction(text + name);
            return name;
        }

        cin.clear();
        logAction("Invalid input: " + text);
        cout << "Error, the name must not be empty\n";
    }
}

Pipe readPipe() {
    Pipe pipe;
    pipe.id = nextId++;
    pipe.name = readName("Enter the pipe name: ");
    pipe.len = readDouble("Enter the length of the pipe (km): ");
    pipe.diametr = readInt("Enter the pipe diameter (mm): ", 1, 1000000);
    pipe.remont = false;
    return pipe;
}

void printPipe(const Pipe& pipe) {
    cout << "Pipe\n";
    cout << "Id: " << pipe.id << endl;
    cout << "Name: " << pipe.name << endl;
    cout << "Length (km): " << pipe.len << endl;
    cout << "Diameter (mm): " << pipe.diametr << endl;
    cout << "Status: " << (pipe.remont ? "under repair" : "in operation") << endl << endl;
}

void editPipe(Pipe& pipe) {
    cout << "Current status: " << (pipe.remont ? "under repair" : "in operation") << endl;
    int choice = readInt("Enter 1 - send to repair, 0 - remove from repair: ", 0, 1);

    pipe.remont = (choice == 1);
    cout << (pipe.remont ? "The pipe is under repair" : "The pipe is in operation") << endl;
    logAction("Pipe id=" + to_string(pipe.id) + (pipe.remont ? " sent to repair" : " removed from repair"));
}

CS readCS() {
    CS cs;
    cs.id = nextId++;
    cs.name = readName("Enter the CS name: ");
    cs.shopcount = readInt("Enter the number of shops: ", 1, 1000000);
    cs.workShopcount = readInt("Enter the number of shops in operation: ", 0, cs.shopcount);
    cs.stationClass = readInt("Enter the station class: ", 1, 1000000);
    return cs;
}

void printCS(const CS& cs) {
    cout << "CS" << endl;
    cout << "Id: " << cs.id << endl;
    cout << "Name: " << cs.name << endl;
    cout << "Shops: " << cs.shopcount << endl;
    cout << "Shops in operation: " << cs.workShopcount << endl;
    cout << "Station class: " << cs.stationClass << endl << endl;
}

void editCS(CS& cs) {
    cout << "Shops in operation: " << cs.workShopcount << " of " << cs.shopcount << "\n";

    int choice = readInt("Enter 1 - start a shop, 0 - stop a shop: ", 0, 1);
    if (choice == 1) {
        if (cs.workShopcount < cs.shopcount) {
            cs.workShopcount++;
            cout << "A shop has been started\n";
        }
        else {
            cout << "All shops are already working\n";
        }
    }
    else {
        if (cs.workShopcount > 0) {
            cs.workShopcount--;
            cout << "A shop has been stopped\n";
        }
        else {
            cout << "There are no working shops\n";
        }
    }
    logAction("CS id=" + to_string(cs.id) + ", shops in operation: " + to_string(cs.workShopcount));
}

double unusedPercent(const CS& cs) {
    return (cs.shopcount - cs.workShopcount) * 100.0 / cs.shopcount;
}

void addPipe(map<int, Pipe>& pipes) {
    Pipe pipe = readPipe();
    pipes[pipe.id] = pipe;
    cout << "Pipe added, id = " << pipe.id << endl << endl;
    logAction("Pipe added, id=" + to_string(pipe.id));
}

void addCS(map<int, CS>& stations) {
    CS cs = readCS();
    stations[cs.id] = cs;
    cout << "CS added, id = " << cs.id << endl << endl;
    logAction("CS added, id=" + to_string(cs.id));
}

template <typename T>
T* findById(map<int, T>& items) {
    if (items.empty()) {
        cout << "There are no such objects yet" << endl;
        return nullptr;
    }
    int id = readInt("Enter the object id: ", 1, 1000000);
    auto it = items.find(id);
    if (it == items.end()) {
        cout << "No object with this id" << endl;
        logAction("Object not found, id=" + to_string(id));
        return nullptr;
    }
    return &it->second;
}

template <typename T>
void deleteById(map<int, T>& items) {
    if (items.empty()) {
        cout << "There are no such objects yet" << endl << endl;
        return;
    }
    int id = readInt("Enter the id to delete: ", 1, 1000000);
    if (items.erase(id) > 0) {
        cout << "Deleted" << endl << endl;
        logAction("Object deleted, id=" + to_string(id));
    }
    else {
        cout << "No object with this id" << endl << endl;
        logAction("Delete failed, no object with id=" + to_string(id));
    }
}

void printAll(const map<int, Pipe>& pipes, const map<int, CS>& stations) {
    logAction("View all objects: pipes=" + to_string(pipes.size()) + ", CS=" + to_string(stations.size()));
    if (pipes.empty()) {
        cout << "There are no pipes yet" << endl << endl;
    }
    for (const auto& item : pipes) {
        printPipe(item.second);
    }
    if (stations.empty()) {
        cout << "There are no CS yet" << endl << endl;
    }
    for (const auto& item : stations) {
        printCS(item.second);
    }
}

template <typename T, typename Check>
vector<int> findIf(const map<int, T>& items, Check check) {
    vector<int> ids;
    for (const auto& item : items) {
        if (check(item.second)) {
            ids.push_back(item.first);
        }
    }
    return ids;
}

template <typename T>
void printFound(const map<int, T>& items, const vector<int>& ids, void (*print)(const T&)) {
    if (ids.empty()) {
        cout << "Nothing found" << endl << endl;
        return;
    }
    for (int id : ids) {
        print(items.at(id));
    }
}

vector<int> filterPipes(const map<int, Pipe>& pipes) {
    int choice = readInt("Filter: 1 - by name, 2 - by repair status, 3 - all pipes: ", 1, 3);
    if (choice == 1) {
        string part = readName("Enter the name (or a part of it): ");
        return findIf(pipes, [&](const Pipe& p) { return p.name.find(part) != string::npos; });
    }
    if (choice == 2) {
        bool status = readInt("Enter 1 - under repair, 0 - in operation: ", 0, 1) == 1;
        return findIf(pipes, [&](const Pipe& p) { return p.remont == status; });
    }
    return findIf(pipes, [](const Pipe&) { return true; });
}

vector<int> filterCS(const map<int, CS>& stations) {
    int choice = readInt("Filter: 1 - by name, 2 - by percent of unused shops: ", 1, 2);
    if (choice == 1) {
        string part = readName("Enter the name (or a part of it): ");
        return findIf(stations, [&](const CS& c) { return c.name.find(part) != string::npos; });
    }
    int minP = readInt("Min percent of unused shops (0-100): ", 0, 100);
    int maxP = readInt("Max percent of unused shops (" + to_string(minP) + "-100): ", minP, 100);
    return findIf(stations, [&](const CS& c) {
        double p = unusedPercent(c);
        return p >= minP && p <= maxP;
        });
}

void searchPipes(const map<int, Pipe>& pipes) {
    vector<int> found = filterPipes(pipes);
    logAction("Pipes found: " + to_string(found.size()));
    printFound(pipes, found, printPipe);
}

void searchCS(const map<int, CS>& stations) {
    vector<int> found = filterCS(stations);
    logAction("CS found: " + to_string(found.size()));
    printFound(stations, found, printCS);
}

vector<int> selectIds(const vector<int>& found) {
    vector<int> chosen;
    while (true) {
        int id = readInt("Enter an id to select (0 - finish): ", 0, 1000000);
        if (id == 0) {
            break;
        }
        if (find(found.begin(), found.end(), id) == found.end()) {
            cout << "This id is not among the found pipes\n";
        }
        else if (find(chosen.begin(), chosen.end(), id) != chosen.end()) {
            cout << "This id is already selected\n";
        }
        else {
            chosen.push_back(id);
        }
    }
    return chosen;
}

void batchEditPipes(map<int, Pipe>& pipes) {
    vector<int> found = filterPipes(pipes);
    logAction("Batch edit: pipes found: " + to_string(found.size()));
    printFound(pipes, found, printPipe);
    if (found.empty()) {
        return;
    }
    int mode = readInt("1 - edit all found, 2 - choose which ones to edit: ", 1, 2);
    vector<int> ids = (mode == 1) ? found : selectIds(found);
    if (ids.empty()) {
        cout << "Nothing selected\n\n";
        logAction("Batch edit: nothing selected");
        return;
    }

    int action = readInt("Enter 1 - send to repair, 0 - remove from repair, 2 - delete: ", 0, 2);
    for (int id : ids) {
        if (action == 2) {
            pipes.erase(id);
            logAction("Batch: pipe deleted, id=" + to_string(id));
        }
        else {
            pipes[id].remont = (action == 1);
            logAction("Batch: pipe changed, id=" + to_string(id));
        }
    }
    cout << "Pipes processed: " << ids.size() << "\n\n";
}

bool savePandC(const string& filename, const map<int, Pipe>& pipes, const map<int, CS>& stations) {
    ofstream out(filename);
    if (!out) {
        return false;
    }

    out << nextId << endl;
    out << pipes.size() << endl;
    for (const auto& item : pipes) {
        const Pipe& p = item.second;
        out << p.id << "\n" << p.name << "\n" << p.len << "\n" << p.diametr << "\n" << p.remont << "\n";
    }

    out << stations.size() << endl;
    for (const auto& item : stations) {
        const CS& c = item.second;
        out << c.id << "\n" << c.name << "\n" << c.shopcount << "\n" << c.workShopcount << "\n" << c.stationClass << "\n";
    }

    return !out.fail();
}

bool loadPipes(istream& in, map<int, Pipe>& pipes, string& error)
{
    int count = 0;
    in >> count;
    if (in.fail() || count < 0) {
        error = "wrong number of pipes";
        return false;
    }
    in.ignore(1000, '\n');

    for (int i = 1; i <= count; i++) {
        string where = "pipe #" + to_string(i) + ": ";
        Pipe p;
        in >> p.id;
        in.ignore(1000, '\n');
        getline(in, p.name);
        in >> p.len >> p.diametr >> p.remont;
        in.ignore(1000, '\n');

        if (in.fail()) {
            error = where + "wrong format or unexpected end of file";
            return false;
        }
        if (p.id <= 0) {
            error = where + "id must be > 0";
            return false;
        }
        if (p.name.empty()) {
            error = where + "empty name";
            return false;
        }
        if (p.len <= 0) {
            error = where + "length must be > 0";
            return false;
        }
        if (p.diametr <= 0) {
            error = where + "diameter must be > 0";
            return false;
        }
        if (pipes.count(p.id) > 0) {
            error = where + "duplicate id " + to_string(p.id);
            return false;
        }
        pipes[p.id] = p;
    }
    return true;
}

bool loadCS(istream& in, map<int, CS>& stations, const map<int, Pipe>& pipes, string& error)
{
    int count = 0;
    in >> count;
    if (in.fail() || count < 0) {
        error = "wrong number of CS";
        return false;
    }
    in.ignore(1000, '\n');

    for (int i = 1; i <= count; i++) {
        string where = "CS #" + to_string(i) + ": ";
        CS c;
        in >> c.id;
        in.ignore(1000, '\n');
        getline(in, c.name);
        in >> c.shopcount >> c.workShopcount >> c.stationClass;
        in.ignore(1000, '\n');

        if (in.fail()) {
            error = where + "wrong format or unexpected end of file";
            return false;
        }
        if (c.id <= 0) {
            error = where + "id must be > 0";
            return false;
        }
        if (c.name.empty()) {
            error = where + "empty name";
            return false;
        }
        if (c.shopcount <= 0) {
            error = where + "number of shops must be > 0";
            return false;
        }
        if (c.stationClass <= 0) {
            error = where + "station class must be > 0";
            return false;
        }
        if (c.workShopcount < 0 || c.workShopcount > c.shopcount) {
            error = where + "wrong number of shops in operation";
            return false;
        }
        if (stations.count(c.id) > 0 || pipes.count(c.id) > 0) {
            error = where + "duplicate id " + to_string(c.id);
            return false;
        }
        stations[c.id] = c;
    }
    return true;
}

bool loadPandC(const string& fileName, map<int, Pipe>& pipes, map<int, CS>& stations, string& error)
{
    ifstream in(fileName);
    if (!in) {
        error = "could not open the file";
        return false;
    }

    int loadedNextId = 0;
    in >> loadedNextId;
    if (in.fail() || loadedNextId <= 0) {
        error = "wrong id counter";
        return false;
    }
    in.ignore(1000, '\n');

    map<int, Pipe> tmpPipes;
    map<int, CS> tmpStations;

    if (!loadPipes(in, tmpPipes, error) || !loadCS(in, tmpStations, tmpPipes, error)) {
        return false;
    }

    int maxId = 0;
    if (!tmpPipes.empty()) {
        maxId = max(maxId, tmpPipes.rbegin()->first);
    }
    if (!tmpStations.empty()) {
        maxId = max(maxId, tmpStations.rbegin()->first);
    }
    if (loadedNextId <= maxId) {
        error = "id counter is not greater than the biggest id";
        return false;
    }

    pipes = tmpPipes;
    stations = tmpStations;
    nextId = loadedNextId;
    return true;
}

void saveCommand(const map<int, Pipe>& pipes, const map<int, CS>& stations) {
    string fileName = readName("Enter the file name to save: ");
    if (savePandC(fileName, pipes, stations)) {
        cout << "Saved to " << fileName << "\n\n";
        logAction("Saved to " + fileName);
    }
    else {
        cout << "Error: could not write " << fileName << "\n\n";
        logAction("Save error: could not write " + fileName);
    }
}

void loadCommand(map<int, Pipe>& pipes, map<int, CS>& stations) {
    string fileName = readName("Enter the file name to load: ");
    string error;
    if (loadPandC(fileName, pipes, stations, error)) {
        cout << "Loaded from " << fileName << "\n\n";
        logAction("Loaded from " + fileName);
    }
    else {
        cout << "The data was not loaded (" << error << ")\n\n";
        logAction("Load error: " + fileName + " - " + error);
    }
}

void printMenu() {
    cout << "Menu\n";
    cout << "1. Add a pipe\n";
    cout << "2. Add CS\n";
    cout << "3. View all objects\n";
    cout << "4. Edit a pipe\n";
    cout << "5. Edit a CS\n";
    cout << "6. Delete a pipe\n";
    cout << "7. Delete a CS\n";
    cout << "8. Search pipes\n";
    cout << "9. Search CS\n";
    cout << "10. Batch edit pipes\n";
    cout << "11. Save\n";
    cout << "12. Load\n";
    cout << "0. Exit\n";
}

int main() {
    map<int, Pipe> pipes;
    map<int, CS> stations;

    logAction("Program started");

    while (1) {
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

        case 4: {
            Pipe* pipe = findById(pipes);
            if (pipe) {
                editPipe(*pipe);
            }
            cout << "\n";
            break;
        }

        case 5: {
            CS* cs = findById(stations);
            if (cs) {
                editCS(*cs);
            }
            cout << "\n";
            break;
        }

        case 6:
            deleteById(pipes);
            break;

        case 7:
            deleteById(stations);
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
            saveCommand(pipes, stations);
            break;

        case 12:
            loadCommand(pipes, stations);
            break;

        case 0:
            cout << "You are out of the menu\n";
            logAction("Program finished");
            return 0;
        }
    }
    return 0;
}