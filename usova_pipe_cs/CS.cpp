#include "CS.h"
#include "utils.h"

using namespace std;

CS::CS() {
    id = 0;
    shopcount = 0;
    workShopcount = 0;
    stationClass = 0;
}

CS::CS(int newId){
    id = newId;
    shopcount = 0;
    workShopcount = 0; 
    stationClass = 0; 
}

void CS::read() {
    name = readName("Enter the CS name: ");
    shopcount = readInt("Enter the number of shops: ", 1, 1000000);
    workShopcount = readInt("Enter the number of shops in operation: ", 0, shopcount);
    stationClass = readInt("Enter the station class: ", 1, 1000000);
}

void CS::print() const {
    cout << "CS" << endl;
    cout << "Id: " << id << endl;
    cout << "Name: " << name << endl;
    cout << "Shops: " << shopcount << endl;
    cout << "Shops in operation: " << workShopcount << endl;
    cout << "Station class: " << stationClass << endl << endl;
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
    logAction("CS id=" + to_string(id) + ", shops in operation: " + to_string(workShopcount));
}

double CS::unusedPercent() const {
    return (shopcount - workShopcount)*100.0/shopcount;
}

int CS::getId() const {
    return id;
}

const string& CS::getName() const {
    return name;
}

void CS::save(ostream& out) const {
    out << id << endl << name << endl << shopcount << endl << workShopcount << endl << stationClass << endl;
}

bool CS::load(istream& in) {
    in >> id;
    in.ignore(1000, '\n');
    getline(in>>ws, name);
    in >> shopcount >> workShopcount >> stationClass;
    in.ignore(1000, '\n');
    return !in.fail() && id > 0 && !name.empty() && shopcount > 0 && workShopcount >= 0 && workShopcount <= shopcount && stationClass > 0;
}