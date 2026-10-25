#ifndef HASH_SCRATCH_CPP
#define HASH_SCRATCH_CPP

#include "product.hpp"
#include <list>
#define MaxIdLength 6

class HashTable
{
private:
    size_t size_of_table; // m
    size_t number_of_keys;
    vector<list<Product>> chain;

public:
    HashTable(size_t m) : size_of_table(m), number_of_keys(0), chain(m) {}

    size_t getSizeOfTable()
    {
        return size_of_table;
    }

    size_t getNumberOfKeys()
    {
        return number_of_keys;
    }

    const vector<list<Product>> &getBuckets() const
    {
        return chain;
    }

    int hash_func(int x)         //hash function
    {
        int p = 100003;
        int a = 23;
        int b = 37;
        int hash_value = (a * x + b) % p % size_of_table;
        return hash_value;
    }

    void Set(Product product)     //inserting the product in hash table
    {
        int key = product.id;
        auto &list = chain[hash_func(key)];
        for (auto &pro : list)
        {
            if (pro.id == key)
            {
                return;
            }
        }
        list.push_back(product);
        number_of_keys++;
    }

    Product *Get(int key)        //extracting the product
    {
        auto &list = chain[hash_func(key)];
        for (auto &pro : list)
        {
            if (pro.id == key)
            {
                return &pro;
            }
        }
        return nullptr;
    }
 
    void Remove(Product product)       //removing the product
    {
        int key = product.id;
        auto &list = chain[hash_func(key)];
        for (auto it = list.begin(); it != list.end(); ++it)
        {
            if (it->id == key)
            {
                list.erase(it);
                number_of_keys--;
                return;
            }
        }
    }
};

#endif