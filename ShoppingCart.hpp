#pragma once

#include "product.hpp"
#include <iosfwd>
#include <stack>

enum class CartResult
{
    Success,
    InvalidQuantity,
    InsufficientStock,
    ItemNotInCart,
    NoChange
};

class ShoppingCart
{
private:
    struct Node
    {
        Product product;
        int quantity;
        Node *next;
    };

    struct Action
    {
        Product product;
        int beforeQuantity;
        int afterQuantity;
    };

    Node *head = nullptr;
    Node *tail = nullptr;
    std::stack<Action> undoStack;
    std::stack<Action> redoStack;

    Node *find(int productId);
    void applyQuantity(const Product &product, int quantity);

public:
    ShoppingCart() = default;
    ~ShoppingCart();

    ShoppingCart(const ShoppingCart &) = delete;
    ShoppingCart &operator=(const ShoppingCart &) = delete;

    CartResult addProduct(const Product &product, int quantity);
    CartResult removeProduct(int productId);
    CartResult setQuantity(int productId, int quantity);
    bool undo();
    bool redo();
    void display(std::ostream &output) const;
};
