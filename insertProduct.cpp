#include "product.hpp"
#include "mapNameToId.hpp"
#include "Hash/Hash.hpp"
#include "Trie/Trie.hpp"
#include "VectPro/VectPro.hpp"

void insert(int id, std::string name, double price, double rating, int quantity)
{
    Product *product = createProduct(id, name, price, rating, quantity);
    mapNameToId(product);
    insertProductHash(product);
    insertProductLinear(product);
    insertProductTrie(product);
    delete product;
} 