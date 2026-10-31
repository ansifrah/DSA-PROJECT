#pragma once

#include <string>
#include <vector>
#include <utility>
using namespace std;

struct Product
{
    int id;
    string name;
    double price;
    double rating;
    int quantity;

    bool operator==(const Product &other) const
    {
        return id == other.id;
    }
};

Product *createProduct(int id, string name, double price, double rating, int quantity);//remain
void insert(int id, std::string name, double price, double rating, int quantity);//remain
Product *GetProduct(const string &name);//remain
Product *searchProduct(int id);//remain
Product *searchProduct(string name);//remain