#include "Trie.hpp"

Trie T;

string normalizeProductKey(const string &name)
{
    string key;
    key.reserve(name.size());

    for (char ch : name)
    {
        if (ch >= 'A' && ch <= 'Z')
        {
            key += static_cast<char>(ch - 'A' + 'a');
        }
        else if (ch >= 'a' && ch <= 'z')
        {
            key += ch;
        }
    }

    return key;
}

void insertProductTrie(Product *p)
{
    T.insertIntoTrie(normalizeProductKey(p->name));
}

void removeProductTrie(Product *p)
{
    T.removeProductTrie(p);
}

void searchProductTrie(string prefix)
{
    T.searchByPrefix(normalizeProductKey(prefix));
}