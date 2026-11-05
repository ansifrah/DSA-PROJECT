#ifndef ORDER_MANAGER_H
#define ORDER_MANAGER_H

#include "Order.h"
#include "Hash/Hash.hpp"
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

struct ExpressPriorityCompare {
    bool operator()(const Order& first, const Order& second) const {
        return first.expressPriority < second.expressPriority;
    }
};

class OrderManager {
private:
    queue<Order> normalOrders;
    priority_queue<Order, vector<Order>, ExpressPriorityCompare> expressOrders;

public:
  void setStock(int productId, int quantity) {
    if (quantity < 0) {
        cout << "Stock quantity cannot be negative.\n";
        return;
    }

    Product* product = searchProductHash(productId);

    if (product == nullptr) {
        cout << "Product not found.\n";
        return;
    }

    product->quantity = quantity;
    cout << "Stock for product " << productId
         << " set to " << quantity << ".\n";
  }

  int getStock(int productId) const {
    Product* product = searchProductHash(productId);

    if (product == nullptr) {
        return 0;
    }

    return product->quantity;
  }

  bool hasEnoughStock(const Order& order) const {
    for (const OrderItem& item : order.items) {
        Product* product = searchProductHash(item.productId);

        if (product == nullptr ||
            item.quantity <= 0 ||
            product->quantity < item.quantity) {
            return false;
        }
    }

    return true;
  }

  void printPendingOrders() const {
    queue<Order> normalCopy = normalOrders;
    priority_queue<Order, vector<Order>, ExpressPriorityCompare> expressCopy = expressOrders;
    bool foundAny = false;

    cout << "Pending normal orders:\n";
    while (!normalCopy.empty()) {
        const Order& order = normalCopy.front();
        cout << "  Order " << order.orderId << " for " << order.customerName << "\n";
        for (const OrderItem& item : order.items) {
            cout << "    Product ID: " << item.productId
                 << ", Quantity: " << item.quantity << "\n";
        }
        normalCopy.pop();
        foundAny = true;
    }

    cout << "Pending express orders (highest priority first):\n";
    while (!expressCopy.empty()) {
        const Order& order = expressCopy.top();
        cout << "  Order " << order.orderId << " for " << order.customerName
             << " (priority " << order.expressPriority << ")\n";
        for (const OrderItem& item : order.items) {
            cout << "    Product ID: " << item.productId
                 << ", Quantity: " << item.quantity << "\n";
        }
        expressCopy.pop();
        foundAny = true;
    }

    if (!foundAny) {
        cout << "There are no pending orders.\n";
    }
  }

  void placeNormalOrder(const Order& order) {
    normalOrders.push(order);
    cout << "Normal order " << order.orderId
         << " added to the queue.\n";
}

  void processNextNormalOrder() {
    if (normalOrders.empty()) {
        cout << "There are no normal orders to process.\n";
        return;
    }

    const Order& nextOrder = normalOrders.front();

    if (!hasEnoughStock(nextOrder)) {
        cout << "Not enough stock for order "
             << nextOrder.orderId << ". Order rejected.\n";
        normalOrders.pop();
        return;
    }

    for (const OrderItem& item : nextOrder.items) {
        Product* product = searchProductHash(item.productId);
        product->quantity -= item.quantity;
    }

    cout << "Processing order " << nextOrder.orderId
         << " for " << nextOrder.customerName << ".\n";

    for (const OrderItem& item : nextOrder.items) {
        cout << "  Product ID: " << item.productId
             << ", Quantity: " << item.quantity << "\n";
    }

    normalOrders.pop();
  }
  void placeExpressOrder(const Order& order) {
    expressOrders.push(order);
    cout << "Express order " << order.orderId
         << " added with priority " << order.expressPriority << ".\n";
}

  void processNextExpressOrder() {
    if (expressOrders.empty()) {
        cout << "There are no express orders to process.\n";
        return;
    }

    const Order& nextOrder = expressOrders.top();

    if (!hasEnoughStock(nextOrder)) {
        cout << "Not enough stock for express order "
             << nextOrder.orderId << ". Order rejected.\n";
        expressOrders.pop();
        return;
    }

    for (const OrderItem& item : nextOrder.items) {
        Product* product = searchProductHash(item.productId);
        product->quantity -= item.quantity;
    }

    cout << "Processing express order " << nextOrder.orderId
         << " for " << nextOrder.customerName
         << " (priority " << nextOrder.expressPriority << ").\n";

    for (const OrderItem& item : nextOrder.items) {
        cout << "  Product ID: " << item.productId
             << ", Quantity: " << item.quantity << "\n";
    }

    expressOrders.pop();
  }
};

#endif
