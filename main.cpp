#include <iostream>
#include <iomanip>
#include <limits>
#include "product.hpp"
#include "Hash/Hash.hpp"
#include "VectPro/VectPro.hpp"

void printProducts(const std::string &filterName, const vector<Product> &products)
{
    std::cout << "\n" << filterName << " (" << products.size() << " products)\n";
    std::cout << "ID\tName\t\tPrice\n";
    for (const Product &item : products)
    {
        std::cout << item.id << '\t' << item.name << "\t\t$"
                  << std::fixed << std::setprecision(2) << item.price << '\n';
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

    std::cout << "Inserted " << (sizeof(inventory) / sizeof(inventory[0]))
              << " products.\n";
    printProducts("Budget: $0-$100", RangeSearchProduct(0, 100,false,true));
    printProducts("Mid-range: over $100 up to $500", RangeSearchProduct(100.01, 500,false,true));
    printProducts("Premium: over $500 up to $1,500", RangeSearchProduct(500.01, 1500,false,true));
    Product *product = searchProductHash(1090);
    if (product != nullptr)
    {
        printProduct(*product);
    }
    else
    {
        std::cout << "\nProduct with ID 1090 was not found in the hash table.\n";
    }
    
    // printProducts("High-end: over $1,500",
    //               BsearchProductByPrice(1500.01, std::numeric_limits<double>::max()));
}