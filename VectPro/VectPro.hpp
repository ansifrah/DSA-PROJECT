#pragma once

#include "../product.hpp"

pair<bool, int> BinarySearch(const vector<Product> &p, double key, bool searchByRating = false);
void insertProductLinear(Product *product);
void removeProductVect(Product *pro);
void sortByPrice(vector<Product> &p, bool reverse);
void sortByRating(vector<Product> &p, bool reverse);
vector<Product> RangeSearchProduct(double min, double max, bool HighToLow, bool SearchByPrice);
pair<int, int> Partition3(vector<Product> &p, int l, int r, bool SortByPrice, bool rev);
void RandomisedQuickSort(vector<Product> &p, int l, int r, bool SortByPrice, bool rev);
void RandomisedQuickSort(vector<Product> &p, bool SortByPrice, bool rev);