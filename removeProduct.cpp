#include "VectPro/VectPro.hpp"
#include "Hash/Hash.hpp"
#include "Trie/Trie.hpp"
#include "mapNameToId.hpp"

void removeProduct(Product *product)
{
    Product productToRemove = *product;
    unmapNameToId(&productToRemove);
    removeProductTrie(&productToRemove);
    removeProductVect(&productToRemove);
    removeProductHash(&productToRemove);
}
