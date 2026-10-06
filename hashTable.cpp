#include "product.hpp"
#include <unordered_map>

std::unordered_map<int, Product *> map;
void insertProductHash(Product *product)
{
    map[product->id] = product;
}

Product *searchProductHash(int id)
{
    auto it = map.find(id);
    if (it == map.end())
    {
        return nullptr;
    }
    return it->second;
}