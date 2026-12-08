#pragma once
#include <fstream>
#include <iostream>
#include <string>

class Pipe {
private:
    static int nextId;
    int id;
    std::string name;
    double len;
    int diametr;
    bool remont;
    int inId;
    int outId;

public:
    Pipe();
    void edit();

    static void setNextId(int value);
    static int readDiameter();                
    static bool diameterAllowed(int d);

    void readWithDiameter(int d);              
    int getId() const;
    int getDiameter() const;
    int getInId() const;
    int getOutId() const;
    bool isFree() const;
    void connect(int in, int out);
    void disconnect();

    bool nameContains(const std::string& part) const;
    bool isRemont() const;
    void setRemont(bool value);

    friend std::ostream& operator<<(std::ostream& out, const Pipe& pipe);
    friend std::ofstream& operator<<(std::ofstream& out, const Pipe& pipe);
    friend std::ifstream& operator>>(std::ifstream& in, Pipe& pipe);
    friend std::istream& operator>>(std::istream& in, Pipe& pipe);
};