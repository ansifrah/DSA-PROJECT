#include "VectPro.hpp"
#include <vector>
#include <algorithm>
#include <iterator>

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
    if (min > max)
    {
        return {};
    }

    vector<Product> product_copy = product;
    SearchByPrice ? sortByPrice(product_copy, false) : sortByRating(product_copy, false);

    const bool searchByRating = !SearchByPrice;
    auto minResult = BinarySearch(product_copy, min, searchByRating);
    auto maxResult = BinarySearch(product_copy, max, searchByRating);
    const int minIndex = minResult.first ? minResult.second : minResult.second + 1;
    int maxIndex = maxResult.second;

    while (maxIndex + 1 < static_cast<int>(product_copy.size()))
    {
        const Product& next = product_copy[maxIndex + 1];
        const double value = SearchByPrice ? next.price : next.rating;
        if (value > max)
        {
            break;
        }
        ++maxIndex;
    }

    if (minIndex > maxIndex || minIndex >= static_cast<int>(product_copy.size()))
    {
        return {};
    }

    vector<Product> result(product_copy.begin() + minIndex,
                           product_copy.begin() + maxIndex + 1);
    if (HighToLow)
    {
        reverse(result.begin(), result.end());
    }
    return result;
}
