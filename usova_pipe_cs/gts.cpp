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
    return cs.unusedPercent() >= param.first &&
        cs.unusedPercent() <= param.second;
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
