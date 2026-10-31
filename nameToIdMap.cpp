#include "product.hpp"
#include "mapNameToId.hpp"
#include "Hash/Hash.hpp"
#include "Trie/Trie.hpp"
#include <unordered_map>

unordered_map<string, int> NameToId;

void mapNameToId(Product *p)
{
    string name = normalizeProductKey(p->name);
    NameToId[name] = p->id;
}

int GetId(const string &name)
{
    return NameToId[name];
}

Product *GetProduct(const string &name)
{
    return searchProductHash(GetId(name));
}