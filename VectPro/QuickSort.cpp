#include "VectPro.hpp"
#include <utility>
#include <algorithm>

pair<int, int> Partition3(vector<Product> &p, int l, int r, bool SortByPrice, bool rev)
{
    double x = SortByPrice ? p[l].price : p[l].rating;
    int m1 = l;
    int m2 = r;
    int i = l + 1;
    double to_compare;
    while (i <= m2)
    {
        to_compare = SortByPrice ? p[i].price : p[i].rating;
        if ((!rev && to_compare < x) || (rev && to_compare > x))
        {
            m1++;
            swap(p[i], p[m1]);
            i++;
        }
        else if ((!rev && to_compare > x) || (rev && to_compare < x))
        {
            swap(p[i], p[m2]);
            m2--;
        }
        else
        {
            i++;
        }
    }
    swap(p[m1], p[l]);
    return {m1, m2};
}

void RandomisedQuickSort(vector<Product> &p, int l, int r, bool SortByPrice, bool rev)
{
    if (l >= r)
        return;
    int pivot = l + rand() % (r - l + 1);
    swap(p[pivot], p[l]);
    auto m = Partition3(p, l, r, SortByPrice, rev);
    int m1 = m.first;
    int m2 = m.second;
    RandomisedQuickSort(p, l, m1 - 1, SortByPrice, rev);
    RandomisedQuickSort(p, m2 + 1, r, SortByPrice, rev);
}

void RandomisedQuickSort(vector<Product> &p, bool SortByPrice, bool rev)
{
    int right = static_cast<int>(p.size() - 1);
    RandomisedQuickSort(p, 0, right, SortByPrice, rev);
}