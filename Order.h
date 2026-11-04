#ifndef ORDER_H
#define ORDER_H

#include <string>
#include <vector>

using namespace std;

struct OrderItem {
    int productId;
    int quantity;
};

struct Order {
    int orderId;
    string customerName;
    vector<OrderItem> items;
    bool isExpress = false;
    int expressPriority = 0;
};

#endif