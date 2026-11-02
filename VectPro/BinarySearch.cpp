#include "VectPro.hpp"
#include <utility>

pair<bool,int> BinarySearch(const vector<Product> &p, double key, bool searchByRating)
{
    int low = 0;
    int high = static_cast<int>(p.size()) - 1;
    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        double currentValue = searchByRating ? p[mid].rating : p[mid].price;
        if (currentValue == key)
        {
            return {true, mid};
        }
        else if (currentValue > key)
        {
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }
    return {false, low - 1};
    //The pair's first defines whether the key in present or not
}