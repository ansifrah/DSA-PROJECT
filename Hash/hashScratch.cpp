#include "Hash.hpp"

HashTable::HashTable(size_t m) : size_of_table(m), number_of_keys(0), chain(m) {}

size_t HashTable::getSizeOfTable()
{
    return size_of_table;
}

size_t HashTable::getNumberOfKeys()
{
    return number_of_keys;
}

const vector<list<Product>> &HashTable::getBuckets() const
{
    return chain;
}

int HashTable::hash_func(int x)
{
    int p = 100003;
    int a = 23;
    int b = 37;
    int hash_value = (a * x + b) % p % size_of_table;
    return hash_value;
}

void HashTable::Set(Product product)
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

Product *HashTable::Get(int key)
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

void HashTable::removeProductHash(Product *product)
{
    int key = product->id;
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