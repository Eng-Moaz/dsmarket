#pragma once
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

struct Product
{
    int id;
    string name;
    double price;
    int quantity;
};

bool operator==(const Product& a, const Product& b)
{
    return a.id == b.id;
}

bool operator>(const Product& a, const Product& b)
{
    return a.id > b.id;
}

ostream& operator<<(ostream& out, const Product& p)
{
    out << left << setw(8) << p.id << setw(15) << p.name << setw(10) << p.price << p.quantity;
    return out;
}
