#include "product.hpp"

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