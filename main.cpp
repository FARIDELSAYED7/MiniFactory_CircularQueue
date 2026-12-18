#include <iostream>
#include <limits>
#include "Queue.h"
#include "Products.h"
#include "Completed.h"

using namespace std;

// Read an integer safely. Returns false if the user enters text or symbols.
bool readInteger(string message, int &number) {
    cout << message;

    if (!(cin >> number)) {
        cout << "Invalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }
    return true;
}

void addNewOrder(CircularQueue &pendingQueue, Product products[], int &nextOrderID) {
    if (isQueueFull(pendingQueue)) {
        cout << "\nPending orders queue is full.\n";
        return;
    }

    displayProducts(products);

    int productID, quantity;
    if (!readInteger("\nEnter Product ID: ", productID)) {
        return;
    }

    int productIndex = searchProductByID(products, productID);
    if (productIndex == -1) {
        cout << "Product not found. Order was not added.\n";
        return;
    }

    if (!readInteger("Enter quantity: ", quantity)) {
        return;
    }

    if (quantity <= 0) {
        cout << "Quantity must be greater than zero.\n";
        return;
    }

    Order newOrder = {nextOrderID, productID, quantity};

    if (enqueue(pendingQueue, newOrder)) {
        cout << "\nOrder added successfully.\n";
        cout << "Order ID: " << nextOrderID << "\n";
        cout << "Product: " << products[productIndex].productName << "\n";
        cout << "Status: Pending\n";
        nextOrderID++;
    }
}

void processNextOrder(CircularQueue &pendingQueue, Product products[],
                      CompletedRecord completedRecords[], int &completedCount) {
    if (isQueueEmpty(pendingQueue)) {
        cout << "\nNo pending orders to process.\n";
        return;
    }

    // Check storage before removing the order from the queue.
    if (completedCount == MAX_COMPLETED_RECORDS) {
        cout << "\nCompleted records array is full.\n";
        return;
    }

    Order currentOrder;
    if (!dequeue(pendingQueue, currentOrder)) {
        cout << "Could not remove the next order.\n";
        return;
    }

    int productIndex = searchProductByID(products, currentOrder.productID);
    if (productIndex == -1) {
        cout << "Product not found. This order could not be completed.\n";
        return;
    }

    // Update the product total and save a completed-order record.
    updateProductTotal(products, productIndex, currentOrder.quantity);

    addCompletedRecord(completedRecords, completedCount,
                       currentOrder, products[productIndex].productName);

    cout << "\n========== ORDER COMPLETED ==========\n";
    cout << "Order ID: " << currentOrder.orderID << "\n";
    cout << "Product: " << products[productIndex].productName << "\n";
    cout << "Quantity produced: " << currentOrder.quantity << "\n";
}

void showProductionReport(Product products[], CircularQueue &pendingQueue,
                          int completedCount) {
    int totalUnits = 0;

    for (int i = 0; i < MAX_PRODUCTS; i++) {
        totalUnits += products[i].totalProduced;
    }

    displayProducts(products);

    cout << "\n========== PRODUCTION REPORT ==========\n";
    cout << "Pending orders: " << pendingQueue.count << "\n";
    cout << "Completed orders: " << completedCount << "\n";
    cout << "Total units produced: " << totalUnits << "\n";
}

int main() {
    // The main file creates the data structures and connects all modules.
    CircularQueue pendingQueue;
    Product products[MAX_PRODUCTS];
    CompletedRecord completedRecords[MAX_COMPLETED_RECORDS];

    int completedCount = 0;
    int nextOrderID = 1;
    int choice;

    initializeQueue(pendingQueue);
    initializeProducts(products);

    do {
        cout << "\n=======================================\n";
        cout << "          MINI FACTORY SYSTEM          \n";
        cout << "=======================================\n";
        cout << "1. Add New Production Order\n";
        cout << "2. View Pending Orders\n";
        cout << "3. Process Next Order\n";
        cout << "4. View Completed Orders\n";
        cout << "5. View Production Report\n";
        cout << "6. Search Product by ID\n";
        cout << "7. Sort Products by Quantity\n";
        cout << "8. View All Products\n";
        cout << "0. Exit\n";
        cout << "=======================================\n";

        if (!readInteger("Enter your choice: ", choice)) {
            continue;
        }

        if (choice == 1) {
            addNewOrder(pendingQueue, products, nextOrderID);
        }
        else if (choice == 2) {
            displayPendingOrders(pendingQueue);
        }
        else if (choice == 3) {
            processNextOrder(pendingQueue, products, completedRecords, completedCount);
        }
        else if (choice == 4) {
            displayCompletedOrders(completedRecords, completedCount);
        }
        else if (choice == 5) {
            showProductionReport(products, pendingQueue, completedCount);
        }
        else if (choice == 6) {
            int id;
            if (readInteger("Enter Product ID: ", id)) {
                int index = searchProductByID(products, id);
                if (index == -1) {
                    cout << "Product not found.\n";
                }
                else {
                    cout << "Product found: " << products[index].productName << "\n";
                    cout << "Total produced: " << products[index].totalProduced << "\n";
                }
            }
        }
        else if (choice == 7) {
            selectionSortByQuantity(products);
            cout << "\nProducts sorted by quantity (highest first).\n";
            displayProducts(products);
        }
        else if (choice == 8) {
            displayProducts(products);
        }
        else if (choice == 0) {
            cout << "\nThank you for using Mini Factory System.\n";
        }
        else {
            cout << "\nInvalid choice. Please choose from 0 to 8.\n";
        }

    } while (choice != 0);

    return 0;
}
