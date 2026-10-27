#include "Pipe.h"
#include "utils.h"

using namespace std;

Pipe::Pipe(){
    id = 0;
    len = 0;
    diametr = 0;
    remont = false;
}

Pipe::Pipe(int newId) {
    id = newId;
    len = 0;
    diametr = 0;
    remont = false;
}

void Pipe::read() {
    name = readName("Enter the pipe name: ");
    len = readDouble("Enter the length of the pipe (km): ");
    diametr = readInt("Enter the pipe diameter (mm): ", 1, 1000000);
    remont = false;
}

void Pipe::print() const {
    cout << "Pipe" << endl;
    cout << "Id: " << id << endl;
    cout << "Name: " << name << endl;
    cout << "Length (km): " << len << endl;
    cout << "Diameter (mm): " << diametr << endl;
    cout << "Status: " << (remont ? "under repair" : "in operation") << endl << endl;
}

void Pipe::edit() {
    int choice = readInt("Enter 1 - send to repair, 0 - remove from repair: ", 0, 1);
    remont = (choice == 1);
    logAction("Pipe id=" + to_string(id) + (remont ? " sent to repair" : " removed from repair"));
}

int Pipe::getId() const {
    return id;
}

const string& Pipe::getName() const {
    return name;
}

bool Pipe::isRemont() const {
    return remont;
}

void Pipe::setRemont(bool value) {
    remont = value;
}

void Pipe::save(ostream& out) const {
    out << id << endl << name << endl << len << endl << diametr << endl << remont << endl;
}

bool Pipe::load(istream& in) {
    in >> id;
    in.ignore(1000, '\n');
    getline(in>>ws, name);
    in >> len >> diametr >> remont;
    in.ignore(1000, '\n');
    return !in.fail() && id > 0 && !name.empty() && len > 0 && diametr > 0;
}