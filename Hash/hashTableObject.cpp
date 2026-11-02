#include "Hash.hpp"

namespace
{
    HashTable productTable(10);
}

void insertProductHash(Product *product)
{
    productTable.Set(*product);
    Rehash(productTable);
}

Product *searchProductHash(int id)
{
    return productTable.Get(id);
}

void removeProductHash(Product *product)
{
    productTable.removeProductHash(product);
}