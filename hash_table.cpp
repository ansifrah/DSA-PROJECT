#include "product.cpp"
#include <unordered_map>
using namespace std;

unordered_map<int, Product *> map;

void insertProduct(Product *product)
{
    map[product->id] = product;
}