#include "product.hpp"
#include <utility>

void Rehash(HashTable &T)
{
    const size_t oldSize = T.getSizeOfTable();
    if (oldSize == 0)
    {
        return;
    }

    const double loadFactor = static_cast<double>(T.getNumberOfKeys()) / oldSize;
    if (loadFactor > 0.9)
    {
        HashTable Tnew(2 * oldSize);
        for (const auto &bucket : T.getBuckets())
        {
            for (const Product &product : bucket)
            {
                Tnew.Set(product);
            }
        }
        T = std::move(Tnew);
    }
}