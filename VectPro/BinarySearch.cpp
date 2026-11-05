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
        if (currentValue >= key)
        {
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }
    if (low < static_cast<int>(p.size()))
    {
        double currentValue = searchByRating ? p[low].rating : p[low].price;
        if (currentValue == key)
        {
            return {true, low};
        }
    }

    return {false, low - 1};
}
