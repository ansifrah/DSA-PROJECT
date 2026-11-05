#include "ShoppingCart.hpp"

#include <iomanip>
#include <ostream>

ShoppingCart::~ShoppingCart()
{
    while (head != nullptr)
    {
        Node *next = head->next;
        delete head;
        head = next;
    }
}

ShoppingCart::Node *ShoppingCart::find(int productId)
{
    for (Node *current = head; current != nullptr; current = current->next)
    {
        if (current->product.id == productId)
        {
            return current;
        }
    }
    return nullptr;
}

void ShoppingCart::applyQuantity(const Product &product, int quantity)
{
    Node *previous = nullptr;
    Node *current = head;
    while (current != nullptr && current->product.id != product.id)
    {
        previous = current;
        current = current->next;
    }

    if (quantity == 0)
    {
        if (current == nullptr)
        {
            return;
        }

        if (previous == nullptr)
        {
            head = current->next;
        }
        else
        {
            previous->next = current->next;
        }
        if (tail == current)
        {
            tail = previous;
        }
        delete current;
        return;
    }

    if (current != nullptr)
    {
        current->quantity = quantity;
        return;
    }

    Node *newNode = new Node{product, quantity, nullptr};
    if (tail == nullptr)
    {
        head = newNode;
    }
    else
    {
        tail->next = newNode;
    }
    tail = newNode;
}

CartResult ShoppingCart::addProduct(const Product &product, int quantity)
{
    if (quantity <= 0)
    {
        return CartResult::InvalidQuantity;
    }

    Node *item = find(product.id);
    const int currentQuantity = item == nullptr ? 0 : item->quantity;
    if (quantity > product.quantity - currentQuantity)
    {
        return CartResult::InsufficientStock;
    }

    const int updatedQuantity = currentQuantity + quantity;
    undoStack.push(Action{product, currentQuantity, updatedQuantity});
    applyQuantity(product, updatedQuantity);
    redoStack = std::stack<Action>();
    return CartResult::Success;
}

CartResult ShoppingCart::removeProduct(int productId)
{
    Node *item = find(productId);
    if (item == nullptr)
    {
        return CartResult::ItemNotInCart;
    }

    undoStack.push(Action{item->product, item->quantity, 0});
    applyQuantity(item->product, 0);
    redoStack = std::stack<Action>();
    return CartResult::Success;
}

CartResult ShoppingCart::setQuantity(int productId, int quantity)
{
    if (quantity < 0)
    {
        return CartResult::InvalidQuantity;
    }

    Node *item = find(productId);
    if (item == nullptr)
    {
        return CartResult::ItemNotInCart;
    }
    if (quantity > item->product.quantity)
    {
        return CartResult::InsufficientStock;
    }
    if (quantity == item->quantity)
    {
        return CartResult::NoChange;
    }

    undoStack.push(Action{item->product, item->quantity, quantity});
    applyQuantity(item->product, quantity);
    redoStack = std::stack<Action>();
    return CartResult::Success;
}

bool ShoppingCart::undo()
{
    if (undoStack.empty())
    {
        return false;
    }

    const Action action = undoStack.top();
    applyQuantity(action.product, action.beforeQuantity);
    undoStack.pop();
    redoStack.push(action);
    return true;
}

bool ShoppingCart::redo()
{
    if (redoStack.empty())
    {
        return false;
    }

    const Action action = redoStack.top();
    applyQuantity(action.product, action.afterQuantity);
    redoStack.pop();
    undoStack.push(action);
    return true;
}

void ShoppingCart::display(std::ostream &output) const
{
    if (head == nullptr)
    {
        output << "\nYour cart is empty.\n";
        return;
    }

    double total = 0.0;
    output << "\nShopping cart\n"
           << "ID\tName\t\tQuantity\tUnit price\tSubtotal\n";
    for (Node *item = head; item != nullptr; item = item->next)
    {
        const double subtotal = item->product.price * item->quantity;
        total += subtotal;
        output << item->product.id << '\t' << item->product.name << "\t\t"
               << item->quantity << "\t\t$" << std::fixed << std::setprecision(2)
               << item->product.price << "\t\t$" << subtotal << '\n';
    }
    output << "Cart total: $" << std::fixed << std::setprecision(2) << total << '\n';
}
