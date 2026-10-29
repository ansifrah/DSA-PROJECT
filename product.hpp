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
};

#include "hashScratch.cpp"

class HashTable;
class Trie;

Product *createProduct(int id, string name, double price, double rating, int quantity);
Product *searchProductHash(int id);
void Rehash(HashTable &T);
pair<bool, int> BinarySearch(const vector<Product> &p, double key, bool searchByRating = false);
void insert(int id, std::string name, double price, double rating, int quantity);
void insertProductLinear(Product pro);
void insertProductHash(Product *product);
void sortByPrice(vector<Product> &p, bool reverse);
void sortByRating(vector<Product> &p, bool reverse);
vector<Product> RangeSearchProduct(double min, double max, bool HighToLow, bool SearchByPrice);
pair<int, int> Partition3(vector<Product> &p, int l, int r, bool SortByPrice, bool rev);
void RandomisedQuickSort(vector<Product> &p, int l, int r, bool SortByPrice, bool rev);
void RandomisedQuickSort(vector<Product> &p, bool SortByPrice, bool rev);