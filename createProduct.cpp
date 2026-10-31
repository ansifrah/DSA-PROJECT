#include "product.hpp"

Product *createProduct(int id, std::string name, double price, double rating, int quantity)
{
    Product *product = new Product();
    product->id = id;
    product->name = name;
    product->price = price;
    product->rating = rating;
    product->quantity = quantity;
    return product;
}