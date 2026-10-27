#pragma once
#include <iostream>
#include <string>

class CS {
private:
    int id;
    std::string name;
    int shopcount;
    int workShopcount;
    int stationClass;

public:
    CS();
    CS(int newId);

    void read();
    void print() const;
    void edit();
    double unusedPercent() const;

    int getId() const;
    const std::string& getName() const;

    void save(std::ostream& out) const;
    bool load(std::istream& in);
};