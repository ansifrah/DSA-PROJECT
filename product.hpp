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

Product *createProduct(int id, string name, double price, double rating, int quantity);
void insert(int id, std::string name, double price, double rating, int quantity);
void removeProduct(Product *product);
Product *GetProduct(const string &name);
Product *searchProduct(int id);
Product *searchProduct(string name);