#include "product.hpp"

Product *searchProduct(int id)
{
    return searchProductHash(id);
}

Product *searchProduct(string name)
{
    return GetProduct(name);
}