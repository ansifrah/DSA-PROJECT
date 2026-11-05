#ifndef CART_HPP
#define CART_HPP

#include "Order.h"
#include <stack>
#include <vector>

using namespace std;

class ShoppingCart {
private:
    struct Node {
        OrderItem item;
        Node* next;

        explicit Node(const OrderItem& value) : item(value), next(nullptr) {}
    };

    Node* head = nullptr;
    stack<vector<OrderItem>> undoStack;
    stack<vector<OrderItem>> redoStack;

    vector<OrderItem> snapshot() const {
        vector<OrderItem> items;
        for (Node* current = head; current != nullptr; current = current->next) {
            items.push_back(current->item);
        }
        return items;
    }

    void clearNodes() {
        while (head != nullptr) {
            Node* next = head->next;
            delete head;
            head = next;
        }
    }

    void appendItem(const OrderItem& item) {
        Node* newNode = new Node(item);
        if (head == nullptr) {
            head = newNode;
            return;
        }

        Node* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newNode;
    }

    void restore(const vector<OrderItem>& items) {
        clearNodes();
        for (const OrderItem& item : items) {
            appendItem(item);
        }
    }

    void recordChange() {
        undoStack.push(snapshot());
        while (!redoStack.empty()) {
            redoStack.pop();
        }
    }

public:
    ShoppingCart() = default;
    ShoppingCart(const ShoppingCart&) = delete;
    ShoppingCart& operator=(const ShoppingCart&) = delete;

    ~ShoppingCart() {
        clearNodes();
    }

    bool addItem(int productId, int quantity) {
        if (quantity <= 0) {
            return false;
        }

        recordChange();
        for (Node* current = head; current != nullptr; current = current->next) {
            if (current->item.productId == productId) {
                current->item.quantity += quantity;
                return true;
            }
        }

        appendItem({productId, quantity});
        return true;
    }

    bool removeItem(int productId) {
        Node* current = head;
        Node* previous = nullptr;

        while (current != nullptr && current->item.productId != productId) {
            previous = current;
            current = current->next;
        }

        if (current == nullptr) {
            return false;
        }

        recordChange();
        if (previous == nullptr) {
            head = current->next;
        } else {
            previous->next = current->next;
        }
        delete current;
        return true;
    }

    int getQuantity(int productId) const {
        for (Node* current = head; current != nullptr; current = current->next) {
            if (current->item.productId == productId) {
                return current->item.quantity;
            }
        }
        return 0;
    }

    vector<OrderItem> getItems() const {
        return snapshot();
    }

    bool empty() const {
        return head == nullptr;
    }

    bool undo() {
        if (undoStack.empty()) {
            return false;
        }

        redoStack.push(snapshot());
        vector<OrderItem> previous = undoStack.top();
        undoStack.pop();
        restore(previous);
        return true;
    }

    bool redo() {
        if (redoStack.empty()) {
            return false;
        }

        undoStack.push(snapshot());
        vector<OrderItem> next = redoStack.top();
        redoStack.pop();
        restore(next);
        return true;
    }

    void clear() {
        clearNodes();
        while (!undoStack.empty()) {
            undoStack.pop();
        }
        while (!redoStack.empty()) {
            redoStack.pop();
        }
    }
};

#endif
