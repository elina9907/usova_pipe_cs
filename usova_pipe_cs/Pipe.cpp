#include "Pipe.h"
#include "utils.h"

using namespace std;

int Pipe::nextId = 1;

Pipe::Pipe() : id(nextId++), len(0), diametr(0), remont(false), inId(0), outId(0) {
}

void Pipe::setNextId(int value) {
    nextId = value;
}

bool Pipe::diameterAllowed(int d) {
    return d == 500 || d == 700 || d == 1000 || d == 1400;
}

int Pipe::readDiameter() {
    while (true) {
        int d = readInt("Enter the pipe diameter in mm (500, 700, 1000, 1400): ", 1, 1000000);
        if (diameterAllowed(d)) {
            return d;
        }
        cout << "Error, allowed diameters: 500, 700, 1000, 1400" << endl;
    }
}
void Pipe::readWithDiameter(int d) {
    name = readLine("Enter the pipe name: ");
    len = readDouble("Enter the length of the pipe (km): ");
    diametr = d;
    remont = false;
}

void Pipe::edit() {
    remont = readInt("Enter 1 - send to repair, 0 - remove from repair: ", 0, 1) == 1;
}

int Pipe::getId() const {
    return id;
}

int Pipe::getDiameter() const {
    return diametr;
}

int Pipe::getInId() const {
    return inId;
}

int Pipe::getOutId() const {
    return outId;
}

bool Pipe::isFree() const {
    return inId == 0 && outId == 0;
}

void Pipe::connect(int in, int out) {
    inId = in;
    outId = out;
}

void Pipe::disconnect() {
    inId = 0;
    outId = 0;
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
    out << "Status: " << (pipe.remont ? "under repair" : "in operation") << endl;
    if (pipe.isFree()) {
        out << "Connection: free" << endl << endl;
    }
    else {
        out << "Connection: CS " << pipe.inId << " -> CS " << pipe.outId << endl << endl;
    }
    return out;
}

ofstream& operator<<(ofstream& out, const Pipe& pipe) {
    out << pipe.id << endl
        << pipe.name << endl
        << pipe.len << endl
        << pipe.diametr << endl
        << pipe.remont << endl
        << pipe.inId << endl
        << pipe.outId << endl;
    return out;
}

istream& operator>>(istream& in, Pipe& pipe) {
    pipe.name = readLine("Enter the pipe name: ");
    pipe.len = readDouble("Enter the length of the pipe (km): ");
    pipe.diametr = Pipe::readDiameter();
    pipe.remont = false;
    return in;
}

ifstream& operator>>(ifstream& in, Pipe& pipe) {
    in >> pipe.id;
    in.ignore(1000, '\n');
    getline(in >> ws, pipe.name);
    in >> pipe.len >> pipe.diametr >> pipe.remont >> pipe.inId >> pipe.outId;
    if (in.fail()
        || pipe.id <= 0
        || pipe.name.empty()
        || pipe.len <= 0
        || !Pipe::diameterAllowed(pipe.diametr)
        || pipe.inId < 0 || pipe.outId < 0
        || (pipe.inId == 0) != (pipe.outId == 0)
        || (pipe.inId != 0 && pipe.inId == pipe.outId)) {
        cout << "No read";
        in.setstate(ios::failbit);
    }
    return in;
}