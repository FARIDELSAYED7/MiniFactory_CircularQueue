#ifndef PRODUCTS_H
#define PRODUCTS_H

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// ===== PRODUCTS MODULE =====
// A fixed array stores products and their total produced quantities.

const int MAX_PRODUCTS = 3;

struct Product {
    int productID;
    string productName;
    int totalProduced;
};

void initializeProducts(Product products[]) {
    products[0] = {101, "Laptop", 0};
    products[1] = {102, "Keyboard", 0};
    products[2] = {103, "Mouse", 0};
}

// Linear Search: checks products one by one using Product ID.
// Returns the array index, or -1 when the product is not found.
int searchProductByID(Product products[], int id) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (products[i].productID == id) {
            return i;
        }
    }
    return -1;
}

void displayProducts(Product products[]) {
    cout << "\n========== PRODUCT LIST ==========\n";
    cout << left << setw(14) << "Product ID"
         << setw(14) << "Product"
         << setw(16) << "Total Produced" << "\n";

    for (int i = 0; i < MAX_PRODUCTS; i++) {
        cout << left << setw(14) << products[i].productID
             << setw(14) << products[i].productName
             << setw(16) << products[i].totalProduced << "\n";
    }
}

void updateProductTotal(Product products[], int productIndex, int quantity) {
    if (productIndex >= 0 && productIndex < MAX_PRODUCTS) {
        products[productIndex].totalProduced += quantity;
    }
}

// Selection Sort: sorts products from highest to lowest total produced.
void selectionSortByQuantity(Product products[]) {
    for (int i = 0; i < MAX_PRODUCTS - 1; i++) {
        int largestIndex = i;

        for (int j = i + 1; j < MAX_PRODUCTS; j++) {
            if (products[j].totalProduced > products[largestIndex].totalProduced) {
                largestIndex = j;
            }
        }

        if (largestIndex != i) {
            Product temp = products[i];
            products[i] = products[largestIndex];
            products[largestIndex] = temp;
        }
    }
}

#endif
