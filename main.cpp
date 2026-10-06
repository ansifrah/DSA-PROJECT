#include <iostream>
#include "product.hpp"

int main()
{
    insert(20, "Laptop", 200.34, 3.4, 20);
    insert(22, "LaptopBag", 20, 5.0, 20);
    insert(2022, "Power bank", 2090, 4.5, 20);
    insert(20212, "earphone", 999, 3.6, 20);
    insert(2032, "Tablet", 200, 4.7, 20);

    Product *product = searchProductHash(20);
    if (product != nullptr)
    {
        std::cout << product->name << '\n';
    }
    vector<Product> products = BsearchProductByPrice(100, 3000);
    for (const Product &item : products)
    {
        std::cout << item.id << "\t" << item.name << "\t" << item.price << "\t" << item.rating << "\t" << item.quantity << '\n';
    }
    cout << "\n";
    vector<Product> temp = BsearchProductByRating(4, 5);
    for (const Product &item : temp)
    {
        std::cout << item.id << "\t" << item.name << "\t" << item.price << "\t" << item.rating << "\t" << item.quantity << '\n';
    }
}