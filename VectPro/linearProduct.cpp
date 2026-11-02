#include "VectPro.hpp"
#include <vector>
#include <algorithm>

vector<Product> product;

void insertProductLinear(Product* pro)
{
    product.push_back(*pro);
}

void sortByPrice(vector<Product> &p, bool reverse)
{
    RandomisedQuickSort(p, true, reverse);
}

void sortByRating(vector<Product> &p, bool reverse)
{
    RandomisedQuickSort(p, false, reverse);
}

void removeProductVect(Product *pro)
{
    product.erase(find(product.begin(),product.end(),*pro));
}

vector<Product> RangeSearchProduct(double min, double max, bool HighToLow, bool SearchByPrice)
{
    vector<Product> product_copy = product;
    SearchByPrice ? sortByPrice(product_copy, HighToLow) : sortByRating(product_copy, HighToLow);
    auto minResult = BinarySearch(product_copy, min);
    auto maxResult = BinarySearch(product_copy, max);
    int min_index = minResult.first ? minResult.second : minResult.second + 1;
    int max_index = maxResult.second;
    if (min_index > max_index)
        return {};
    return vector<Product>(product_copy.begin() + min_index, product_copy.begin() + max_index + 1);
}