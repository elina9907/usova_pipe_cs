#pragma once
#include <iostream>
#include <string>

class Pipe {
private:
    int id;
    std::string name;
    double len;
    int diametr;
    bool remont;

public:
    Pipe();
    Pipe(int newId);//!!тоже самое для чего это.Убрать

    void read();
    void print() const;
    void edit();

    int getId() const;
    const std::string& getName() const;
    bool isRemont() const;
    void setRemont(bool value);

    void save(std::ostream& out) const;
    bool load(std::istream& in);
};