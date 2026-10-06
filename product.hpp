#pragma once

#include <string>
#include <vector>
#include <utility>
using namespace std;

struct Product
{
    int id;
    std::string name;
    double price;
    double rating;
    int quantity;
};

Product *createProduct(int id, std::string name, double price,double rating, int quantity);
Product *searchProductHash(int id);
pair<bool,int> BinarySearch(const vector<Product> &p, double key, bool searchByRating = false);
void insert(int id, std::string name, double price,double rating, int quantity);
void insertProductLinear(Product pro);
void insertProductHash(Product *product);
bool customPriceFnc(Product &a, Product &b);
bool customPriceFncRev(Product &a, Product &b);
bool customRatingFnc(Product &a, Product &b);
bool customRatingFncRev(Product &a, Product &b);
void sortByPrice(vector<Product> &p, bool reverse);
void sortByRating(vector<Product> &p, bool reverse);
vector<Product> BsearchProductByPrice(double min, double max);
vector<Product> BsearchProductByRating(double min, double max);