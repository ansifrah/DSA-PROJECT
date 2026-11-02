#pragma once

#include "../product.hpp"
#include <list>
#include <vector>

class HashTable
{
private:
    size_t size_of_table;
    size_t number_of_keys;
    vector<list<Product>> chain;

public:
    HashTable(size_t m);

    size_t getSizeOfTable();
    size_t getNumberOfKeys();
    const vector<list<Product>> &getBuckets() const;
    int hash_func(int x);
    void Set(Product product);
    Product *Get(int key);
    void removeProductHash(Product *product);
};

void Rehash(HashTable &T);
void insertProductHash(Product *product);
void removeProductHash(Product *product);
Product *searchProductHash(int id);