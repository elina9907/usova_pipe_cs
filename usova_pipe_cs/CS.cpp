#include "CS.h"
#include "utils.h"

using namespace std;

int CS::nextId = 1;

CS::CS() : id(nextId++), shopcount(0),
workShopcount(0), stationClass(0) {
}

void CS::setNextId(int value) {
    nextId = value;
}

void CS::edit() {
    cout << "Shops in operation: " << workShopcount << " of " << shopcount << endl;
    int choice = readInt("Enter 1 - start a shop, 0 - stop a shop: ", 0, 1);
    if (choice == 1 && workShopcount < shopcount) {
        workShopcount++;
    }
    else if (choice == 0 && workShopcount > 0) {
        workShopcount--;
    }
    else {
        cout << "Nothing changed" << endl;
    }
}

double CS::unusedPercent() const {
    return (shopcount - workShopcount) * 100.0 / shopcount;
}

int CS::getId() const {
    return id;
}

bool CS::nameContains(const string& part) const {
    return name.find(part) != string::npos;
}

ostream& operator<<(ostream& out, const CS& cs) {
    out << "CS" << endl;
    out << "Id: " << cs.id << endl;
    out << "Name: " << cs.name << endl;
    out << "Shops: " << cs.shopcount << endl;
    out << "Shops in operation: " << cs.workShopcount << endl;
    out << "Unused shops: " << cs.unusedPercent() << "%" << endl;
    out << "Station class: " << cs.stationClass << endl << endl;

    return out;
}

ofstream& operator<<(ofstream& out, const CS& cs) {
    out << cs.id << endl
        << cs.name << endl
        << cs.shopcount << endl
        << cs.workShopcount << endl
        << cs.stationClass << endl;
    return out;
}

istream& operator>>(istream& in, CS& cs) {
    cs.name = readLine("Enter the CS name: ");
    cs.shopcount = readInt("Enter the number of shops: ", 1, 1000000);
    cs.workShopcount = readInt("Enter the number of shops in operation: ", 0, cs.shopcount);
    cs.stationClass = readInt("Enter the station class: ", 1, 1000000);
    return in;
}

ifstream& operator>>(ifstream& in, CS& cs) {
    in >> cs.id;
    in.ignore(1000, '\n');
    getline(in >> ws, cs.name);
    in >> cs.shopcount >> cs.workShopcount >> cs.stationClass;
    if (in.fail()
        || cs.id <= 0
        || cs.name.empty()
        || cs.shopcount <= 0
        || cs.workShopcount < 0 || cs.workShopcount > cs.shopcount
        || cs.stationClass <= 0) {
        cout << "No read";
        in.setstate(ios::failbit);
    }
    return in;
}