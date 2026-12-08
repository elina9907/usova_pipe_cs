#pragma once
#include <fstream>
#include <iostream>
#include <string>

class CS {
private:
    static int nextId;  
    int id;
    std::string name;
    int shopcount;
    int workShopcount;
    int stationClass;

public:
    CS();
    void edit();
    double unusedPercent() const;

    static void setNextId(int value);

    int getId() const;
    bool nameContains(const std::string& part) const;

    friend std::ostream& operator<<(std::ostream& out, const CS& cs);
    friend std::ofstream& operator<<(std::ofstream& out, const CS& cs);
    friend std::ifstream& operator>>(std::ifstream& in, CS& cs);
    friend std::istream& operator>>(std::istream& in, CS& cs);
};