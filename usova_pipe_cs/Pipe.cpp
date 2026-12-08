#include "Pipe.h"
#include "utils.h"

using namespace std;

int Pipe::nextId = 1;

Pipe::Pipe() : id(nextId++), len(0), diametr(0), remont(false) {
}

void Pipe::setNextId(int value) {
    nextId = value;
}

void Pipe::edit() {
    remont = readInt("Enter 1 - send to repair, 0 - remove from repair: ", 0, 1) == 1;
}

int Pipe::getId() const {
    return id;
}

bool Pipe::nameContains(const string& part) const {
    return name.find(part) != string::npos;
}

bool Pipe::isRemont() const {
    return remont;
}

void Pipe::setRemont(bool value) {
    remont = value;
}

ostream& operator<<(ostream& out, const Pipe& pipe) {
    out << "Pipe" << endl;
    out << "Id: " << pipe.id << endl;
    out << "Name: " << pipe.name << endl;
    out << "Length (km): " << pipe.len << endl;
    out << "Diameter (mm): " << pipe.diametr << endl;
    out << "Status: " << (pipe.remont ? "under repair" : "in operation") << endl << endl;
    return out;
}

ofstream& operator<<(ofstream& out, const Pipe& pipe) {
    out << pipe.id << endl
        << pipe.name << endl
        << pipe.len << endl
        << pipe.diametr << endl
        << pipe.remont << endl;
    return out;
}

istream& operator>>(istream& in, Pipe& pipe) {
    pipe.name = readLine("Enter the pipe name: ");
    pipe.len = readDouble("Enter the length of the pipe (km): ");
    pipe.diametr = readInt("Enter the pipe diameter (mm): ", 1, 1000000);
    pipe.remont = false;
    return in;
}

ifstream& operator>>(ifstream& in, Pipe& pipe) {
    in >> pipe.id;
    in.ignore(1000, '\n');
    getline(in >> ws, pipe.name);
    in >> pipe.len >> pipe.diametr >> pipe.remont;
    if (in.fail()
        || pipe.id <= 0
        || pipe.name.empty()
        || pipe.len <= 0
        || pipe.diametr <= 0) {
        cout << "No read";
        in.setstate(ios::failbit);
    }
    return in;
}