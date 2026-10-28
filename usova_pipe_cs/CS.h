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
    CS(int newId);//!!!для чего нам эта переменная, если пользователь не вводит Id сам

    void read();
    void print() const;//!!перегрузка компонентов, не правильно 
    void edit();
    double unusedPercent() const;

    int getId() const;
    const std::string& getName() const;

    void save(std::ostream& out) const;
    bool load(std::istream& in);
};