#include "VectPro/VectPro.hpp"
#include "Hash/Hash.hpp"
#include "Trie/Trie.hpp"

void removeProduct(Product *product)
{
    Product productToRemove = *product;
    removeProductTrie(&productToRemove);
    removeProductVect(&productToRemove);
    removeProductHash(&productToRemove);
}