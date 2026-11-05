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

void unmapNameToId(Product *p)
{
    const string name = normalizeProductKey(p->name);
    auto it = NameToId.find(name);
    if (it != NameToId.end() && it->second == p->id)
    {
        NameToId.erase(it);
    }
}

int GetId(const string &name)
{
    auto it = NameToId.find(normalizeProductKey(name));
    return it == NameToId.end() ? -1 : it->second;
}

Product *GetProduct(const string &name)
{
    auto it = NameToId.find(normalizeProductKey(name));
    return it == NameToId.end() ? nullptr : searchProductHash(it->second);
}
