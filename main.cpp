#include <iostream>
#include <iomanip>
#include <limits>
#include "product.hpp"
#include "Hash/Hash.hpp"
#include "VectPro/VectPro.hpp"
#include "OrderManager.h"
#include "Trie/Trie.hpp"
#include "Cart.hpp"
#include "mapNameToId.hpp"

void printProducts(const std::string &filterName, const vector<Product> &products)
{
    std::cout << "\n"
              << filterName << " (" << products.size() << " products)\n";
    std::cout << std::left << std::setw(8) << "ID"
              << std::setw(34) << "Name"
              << std::right << std::setw(13) << "Price"
              << std::setw(10) << "Rating"
              << std::setw(10) << "Stock" << '\n';
    std::cout << std::string(75, '-') << '\n';
    for (const Product &item : products)
    {
        std::cout << std::left << std::setw(8) << item.id
                  << std::setw(34) << item.name
                  << std::right << '$' << std::setw(12)
                  << std::fixed << std::setprecision(2) << item.price
                  << std::setw(10) << item.rating
                  << std::setw(10) << item.quantity << '\n';
    }
}

void printProduct(const Product &product)
{
    std::cout << "\nProduct found in hash table:\n"
              << "ID: " << product.id << '\n'
              << "Name: " << product.name << '\n'
              << "Price: $" << std::fixed << std::setprecision(2) << product.price << '\n'
              << "Rating: " << product.rating << '\n'
              << "Quantity: " << product.quantity << '\n';
}

int main()
{
    const Product inventory[] = {
        {1001, "USB Cable", 8.99, 4.2, 50},
        {1002, "Phone Case", 12.50, 4.1, 35},
        {1003, "Screen Guard", 6.75, 4.0, 60},
        {1004, "Mouse Pad", 9.99, 4.3, 25},
        {1005, "Earbuds", 29.99, 4.4, 20},
        {1006, "Desk Lamp", 24.50, 4.2, 18},
        {1007, "Water Bottle", 15.00, 4.5, 30},
        {1008, "Notebook", 4.99, 4.0, 100},
        {1009, "Pen Set", 7.50, 4.1, 80},
        {1010, "Laptop Sleeve", 22.00, 4.3, 22},
        {1011, "Bluetooth Speaker", 45.00, 4.4, 16},
        {1012, "Webcam", 59.99, 4.2, 12},
        {1013, "Keyboard", 39.50, 4.3, 15},
        {1014, "Wireless Mouse", 27.99, 4.5, 24},
        {1015, "Power Bank", 34.99, 4.4, 19},
        {1016, "Travel Mug", 18.75, 4.1, 28},
        {1017, "HDMI Cable", 11.99, 4.0, 40},
        {1018, "Phone Stand", 13.25, 4.2, 32},
        {1019, "Fitness Band", 79.99, 4.1, 10},
        {1020, "Router", 89.50, 4.3, 9},
        {1021, "External SSD", 129.99, 4.7, 8},
        {1022, "Mechanical Keyboard", 115.00, 4.6, 7},
        {1023, "Noise Cancelling Headphones", 199.99, 4.8, 6},
        {1024, "Smart Watch", 179.50, 4.5, 8},
        {1025, "Monitor Stand", 54.99, 4.2, 14},
        {1026, "Microphone", 149.00, 4.4, 5},
        {1027, "Graphics Tablet", 239.99, 4.3, 4},
        {1028, "Wi-Fi Extender", 69.00, 4.0, 11},
        {1029, "Portable Projector", 349.99, 4.1, 3},
        {1030, "Office Chair", 299.00, 4.2, 5},
        {1031, "Tablet", 429.99, 4.5, 7},
        {1032, "Smartphone", 699.00, 4.6, 9},
        {1033, "Ultrawide Monitor", 549.99, 4.4, 4},
        {1034, "Mirrorless Camera", 899.00, 4.7, 3},
        {1035, "Laptop", 1199.99, 4.8, 6},
        {1036, "Gaming Console", 499.99, 4.5, 5},
        {1037, "4K Television", 799.00, 4.4, 4},
        {1038, "Robot Vacuum", 629.99, 4.2, 3},
        {1039, "Drone", 949.50, 4.3, 2},
        {1040, "Home Theater System", 1399.00, 4.6, 2},
        {1041, "Gaming Laptop", 1899.99, 4.7, 3},
        {1042, "OLED Television", 2499.00, 4.8, 2},
        {1043, "Professional Camera", 3299.99, 4.9, 2},
        {1044, "Workstation Desktop", 2799.00, 4.6, 1},
        {1045, "Laser Projector", 2199.50, 4.5, 1},
        {1046, "Smart Refrigerator", 1899.00, 4.2, 2},
        {1047, "Electric Scooter", 1599.99, 4.3, 3},
        {1048, "3D Printer", 1099.00, 4.1, 2},
        {1049, "Studio Monitor Pair", 749.99, 4.4, 4},
        {1050, "NAS Storage", 599.00, 4.3, 5},
    };

    for (const Product &item : inventory)
    {
        insert(item.id, item.name, item.price, item.rating, item.quantity);
    }
    OrderManager orderManager;
    ShoppingCart cart;
    int nextOrderId = 1;

    const string ADMIN_PASSWORD = "admin123";
    int roleChoice;
    bool isAdmin = false;

    cout << "\n=== Welcome ===\n";
    cout << "1. Admin\n";
    cout << "2. Customer\n";
    cout << "Choose your role: ";
    cin >> roleChoice;

    if (roleChoice == 1) {
       string password;

       cout << "Enter admin password: ";
       cin >> password;

       if (password != ADMIN_PASSWORD) {
         cout << "Incorrect password. Exiting.\n";
         return 0;
     }

     isAdmin = true;
    } else if (roleChoice != 2) {
       cout << "Invalid role selection. Exiting.\n";
       return 0;
    }
    int choice;

    do {
     if (isAdmin) {
      cout << "\n=== Admin Menu ===\n";
      cout << "4. Set product stock\n";
      cout << "7. Process next normal order\n";
      cout << "8. Process highest-priority express order\n";
      cout << "9. Check product stock\n";
      cout << "20. View pending orders\n";
      cout << "21. Add a product\n";
      cout << "22. Remove a product\n";
      cout << "23. Update a product\n";
     } else {
       cout << "\n=== Customer Menu ===\n";
       cout << "1. View products\n";
       cout << "2. Search product by ID\n";
       cout << "3. Search products by name prefix\n";
       cout << "5. Place normal order\n";
       cout << "6. Place express order\n";
       cout << "10. Add product to cart\n";
       cout << "11. Remove product from cart\n";
       cout << "12. View cart\n";
       cout << "13. Undo cart change\n";
       cout << "14. Redo cart change\n";
       cout << "15. Search products by price range\n";
       cout << "16. View products sorted by rating (high to low)\n";
      }

    cout << "99. Switch role\n";
    cout << "0. Exit\n";
    cout << "Choose an option: ";
    cin >> choice;

    bool allowed = (choice == 0);

    if (isAdmin) {
       allowed = allowed || choice == 4 || choice == 7 ||
              choice == 8 || choice == 9 ||
              (choice >= 20 && choice <= 23) || choice == 99;
    } else {
        allowed = allowed || choice == 1 || choice == 2 ||
              choice == 3 || choice == 5 || choice == 6 ||
              (choice >= 10 && choice <= 16) || choice == 99;
    }

    if (!allowed) {
       cout << "That option is not available for this role.\n";
       continue;
    }

    if (choice == 99) {
        int newRole;
        cout << "Switch to: 1. Admin  2. Customer\nChoose a role: ";
        cin >> newRole;

        if (newRole == 1) {
            string password;
            cout << "Enter admin password: ";
            cin >> password;
            if (password == ADMIN_PASSWORD) {
                isAdmin = true;
                cout << "Admin role activated.\n";
            } else {
                cout << "Incorrect password. Your current role is unchanged.\n";
            }
        } else if (newRole == 2) {
            isAdmin = false;
            cout << "Customer role activated.\n";
        } else {
            cout << "Invalid role selection. Your current role is unchanged.\n";
        }
        continue;
    }


     switch (choice) {
        case 0:
            cout << "Exiting the program.\n";
            break;
        case 1: {
           vector<Product> allProducts =
            RangeSearchProduct(0, 100000, false, true);

           printProducts("All products, sorted by price", allProducts);
           break;
        }
        case 2: {
            int productId;

            cout << "Enter product ID: ";
            cin >> productId;

            Product* foundProduct = searchProductHash(productId);

            if (foundProduct != nullptr) {
                printProduct(*foundProduct);
            } else {
                cout << "Product not found.\n";
            }

            break;
        }
        case 3: {
            string prefix;

         cout << "Enter the beginning of a product name: ";
         cin >> prefix;

         searchProductTrie(prefix);
         break;
        }

        case 4: {
            int productId;
            int quantity;

            cout << "Enter product ID: ";
            cin >> productId;

            cout << "Enter new stock quantity: ";
            cin >> quantity;

            orderManager.setStock(productId, quantity);
            break;
        }
        case 5: {
            Order normalOrder;

            if (cart.empty()) {
                cout << "Your cart is empty. Add products before placing an order.\n";
                break;
            }

            normalOrder.orderId = nextOrderId++;

            cout << "Enter customer name (one word): ";
            cin >> normalOrder.customerName;

            normalOrder.items = cart.getItems();
            if (!orderManager.hasEnoughStock(normalOrder)) {
                cout << "The cart has invalid quantities or insufficient stock. "
                     << "Update it and try again.\n";
                break;
            }

          orderManager.placeNormalOrder(normalOrder);
          cart.clear();
          break;
        }
        case 6: {
           Order expressOrder;

           expressOrder.isExpress = true;

           if (cart.empty()) {
              cout << "Your cart is empty. Add products before placing an order.\n";
              break;
           }

           expressOrder.orderId = nextOrderId++;

           cout << "Enter customer name (one word): ";
           cin >> expressOrder.customerName;

           cout << "Enter express priority (higher number = sooner): ";
           cin >> expressOrder.expressPriority;

           expressOrder.items = cart.getItems();
           if (!orderManager.hasEnoughStock(expressOrder)) {
              cout << "The cart has invalid quantities or insufficient stock. "
                   << "Update it and try again.\n";
              break;
           }

          orderManager.placeExpressOrder(expressOrder);
          cart.clear();
          break;
        }
        case 7:
          orderManager.processNextNormalOrder();
          break;
        case 8:
          orderManager.processNextExpressOrder();
          break;
        case 9: {
             int productId;

             cout << "Enter product ID: ";
             cin >> productId;

             cout << "Available stock: "
                  << orderManager.getStock(productId) << "\n";
             break;
        }
        case 20:
            orderManager.printPendingOrders();
            break;
        case 21: {
            int productId;
            double price;
            double rating;
            int quantity;
            string name;

            cout << "Enter new product ID: ";
            cin >> productId;
            if (searchProductHash(productId) != nullptr) {
                cout << "A product with that ID already exists.\n";
                break;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter product name: ";
            getline(cin, name);
            if (name.empty() || normalizeProductKey(name).empty()) {
                cout << "Product name must contain letters.\n";
                break;
            }
            if (GetProduct(name) != nullptr) {
                cout << "A product with that name already exists.\n";
                break;
            }

            cout << "Enter price: ";
            cin >> price;
            cout << "Enter rating (0 to 5): ";
            cin >> rating;
            cout << "Enter stock quantity: ";
            cin >> quantity;
            if (price < 0 || rating < 0 || rating > 5 || quantity < 0) {
                cout << "Price and stock must be nonnegative; rating must be 0 to 5.\n";
                break;
            }

            insert(productId, name, price, rating, quantity);
            cout << "Product " << name << " added.\n";
            break;
        }
        case 22: {
            int productId;
            cout << "Enter product ID to remove: ";
            cin >> productId;
            Product* productToRemove = searchProductHash(productId);
            if (productToRemove == nullptr) {
                cout << "Product not found.\n";
                break;
            }
            string removedName = productToRemove->name;
            removeProduct(productToRemove);
            cout << "Product " << removedName << " removed.\n";
            break;
        }
        case 23: {
            int productId;
            cout << "Enter product ID to update: ";
            cin >> productId;
            Product* existingProduct = searchProductHash(productId);
            if (existingProduct == nullptr) {
                cout << "Product not found.\n";
                break;
            }

            Product updatedProduct = *existingProduct;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter new product name: ";
            getline(cin, updatedProduct.name);
            if (updatedProduct.name.empty() || normalizeProductKey(updatedProduct.name).empty()) {
                cout << "Product name must contain letters.\n";
                break;
            }
            Product* sameNameProduct = GetProduct(updatedProduct.name);
            if (sameNameProduct != nullptr && sameNameProduct->id != productId) {
                cout << "Another product already uses that name.\n";
                break;
            }

            cout << "Enter new price: ";
            cin >> updatedProduct.price;
            cout << "Enter new rating (0 to 5): ";
            cin >> updatedProduct.rating;
            cout << "Enter new stock quantity: ";
            cin >> updatedProduct.quantity;
            if (updatedProduct.price < 0 || updatedProduct.rating < 0 ||
                updatedProduct.rating > 5 || updatedProduct.quantity < 0) {
                cout << "Price and stock must be nonnegative; rating must be 0 to 5.\n";
                break;
            }

            removeProduct(existingProduct);
            insert(updatedProduct.id, updatedProduct.name, updatedProduct.price,
                   updatedProduct.rating, updatedProduct.quantity);
            cout << "Product updated.\n";
            break;
        }
        case 10: {
            int productId;
            int quantity;

            cout << "Enter product ID to add: ";
            cin >> productId;
            Product* product = searchProductHash(productId);
            if (product == nullptr) {
                cout << "Product not found.\n";
                break;
            }

            cout << "Enter quantity: ";
            cin >> quantity;
            if (quantity <= 0 ||
                cart.getQuantity(productId) + quantity > orderManager.getStock(productId)) {
                cout << "Quantity must be positive and within available stock.\n";
                break;
            }

            cart.addItem(productId, quantity);
            cout << quantity << " x " << product->name << " added to your cart.\n";
            break;
        }
        case 11: {
            int productId;
            cout << "Enter product ID to remove from cart: ";
            cin >> productId;
            if (cart.removeItem(productId)) {
                cout << "Product removed from your cart.\n";
            } else {
                cout << "That product is not in your cart.\n";
            }
            break;
        }
        case 12: {
            vector<OrderItem> items = cart.getItems();
            if (items.empty()) {
                cout << "Your cart is empty.\n";
                break;
            }
            cout << "Your cart:\n";
            for (const OrderItem& item : items) {
                Product* product = searchProductHash(item.productId);
                cout << "  " << (product ? product->name : "Unknown product")
                     << " (ID " << item.productId << "), quantity: "
                     << item.quantity << "\n";
            }
            break;
        }
        case 13:
            cout << (cart.undo() ? "Undid the last cart change.\n"
                                 : "There is no cart change to undo.\n");
            break;
        case 14:
            cout << (cart.redo() ? "Restored the undone cart change.\n"
                                 : "There is no cart change to redo.\n");
            break;
        case 15: {
            double minPrice;
            double maxPrice;
            cout << "Enter minimum price: ";
            cin >> minPrice;
            cout << "Enter maximum price: ";
            cin >> maxPrice;
            if (minPrice < 0 || maxPrice < minPrice) {
                cout << "Enter a nonnegative minimum and a maximum no smaller than it.\n";
                break;
            }
            vector<Product> matches = RangeSearchProduct(minPrice, maxPrice, false, true);
            printProducts("Products in the price range", matches);
            break;
        }
        case 16: {
            vector<Product> ratedProducts = RangeSearchProduct(0, 5, true, false);
            printProducts("Products sorted by rating (high to low)", ratedProducts);
            break;
        }
        default:
            cout << "We will connect this option next.\n";
            break;
    }

  } while (choice != 0);
}
