#include "VectPro/VectPro.hpp"
#include "Hash/Hash.hpp"
#include "Trie/Trie.hpp"

void removeProduct(Product *product)
{
    removeProductHash(product);
    removeProductTrie(product);
    removeProductVect(product);
}