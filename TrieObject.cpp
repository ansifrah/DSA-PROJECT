#include "product.hpp"
#include <algorithm>
#include <cctype>

Trie T;

void insertProductTrie(Product *p)
{

    // Remove all whitespaces
    string productName = p->name;
    productName.erase(remove_if(productName.begin(), productName.end(),
                                [](unsigned char c)
                                { return isspace(c); }),
                      productName.end());

    // Convert to lowercase
    transform(productName.begin(), productName.end(), productName.begin(),
              [](unsigned char c)
              { return tolower(c); });
    T.insertIntoTrie(productName);
}

void searchProductTrie(string prefix)
{
    T.searchByPrefix(prefix);
}