#include "product.hpp"
#include <vector>
#include <algorithm>

vector<Product> product;

void insertProductLinear(Product pro)
{
    product.push_back(pro);
}

// For price
bool customPriceFnc(Product &a, Product &b)
{
    return a.price < b.price;
}

bool customPriceFncRev(Product &a, Product &b)
{
    return a.price > b.price;
}
//

// For rating
bool customRatingFnc(Product &a, Product &b)
{
    return a.rating < b.rating;
}

bool customRatingFncRev(Product &a, Product &b)
{
    return a.rating > b.rating;
}
//

void sortByPrice(vector<Product> &p, bool reverse)
{
    if (reverse)
        sort(p.begin(), p.end(), customPriceFncRev);
    else
        sort(p.begin(), p.end(), customPriceFnc);
}

void sortByRating(vector<Product> &p, bool reverse)
{
    if (reverse)
        sort(p.begin(), p.end(), customRatingFncRev);
    else
        sort(p.begin(), p.end(), customRatingFnc);
}

vector<Product> BsearchProductByPrice(double min, double max)
{
    vector<Product> product_copy = product;
    sortByPrice(product_copy, false);
    auto minResult = BinarySearch(product_copy, min);
    auto maxResult = BinarySearch(product_copy, max);
    int min_index = minResult.first ? minResult.second : minResult.second + 1;
    int max_index = maxResult.second;
    if (min_index > max_index)
        return {};
    return vector<Product>(product_copy.begin() + min_index, product_copy.begin() + max_index + 1);
}

vector<Product> BsearchProductByRating(double min, double max)
{
    vector<Product> product_copy = product;
    sortByRating(product_copy, false);
    auto minResult = BinarySearch(product_copy, min, true);
    auto maxResult = BinarySearch(product_copy, max, true);
    int min_index = minResult.first ? minResult.second : minResult.second + 1;
    int max_index = maxResult.second;
    if (min_index > max_index)
        return {};
    return vector<Product>(product_copy.begin() + min_index, product_copy.begin() + max_index + 1);
}