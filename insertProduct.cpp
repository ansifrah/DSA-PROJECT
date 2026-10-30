#include "product.hpp"

void insert(int id, std::string name, double price, double rating, int quantity)
{
    Product *product = createProduct(id, name, price, rating, quantity);
    insertProductHash(product);
    insertProductLinear(product);
    insertProductTrie(product);
    delete product;
}